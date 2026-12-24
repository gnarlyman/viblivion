// Native Vulkan port of VolumetricFireCS (Community Shaders PR #3366).
// Shader math (MainPS / CompositePS / FireGradient / Sharpen / Rolloff / joint bilateral upsample)
// ported directly from VolumetricFire.hlsl:
//   Copyright (c) ApocryphaRealm / Skyrim Community Shaders contributors — GPL-3.0.
// Reads baked 3D fluid fire loops from Data\Shaders\VolumetricFire\<Kind>\volume.vf3d
// (R = temperature 0..1, G = sqrt(flame/flamePeak), B = sqrt(density/densityPeak), 5 mips).
// Enabled with environment variable VK_RHI_REAL_FIRE=1 (replace vanilla flames)
// or VK_RHI_REAL_FIRE=2 (overlay alongside vanilla flames).
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace rhi
{

static std::atomic<bool> s_bRealFireReady{ false };

bool IsRealFireReady()
{
    return s_bRealFireReady.load(std::memory_order_acquire);
}

int GetRealFireMode()
{
    static int s_mode = -1;
    if (s_mode < 0)
    {
        const char* env = getenv("VK_RHI_REAL_FIRE");
        s_mode = env ? atoi(env) : 0;
        if (s_mode < 0 || s_mode > 2)
            s_mode = 0;
        if (s_mode)
            Log("RealFire: enabled VolumetricFireCS port (mode=%d)", s_mode);
    }
    return s_mode;
}

namespace vk
{

namespace
{

static constexpr uint32_t kVfMagic = 0x44334656u; // 'VF3D'
static constexpr uint32_t kNumKinds = REAL_FIRE_KIND_COUNT; // 4: Candle, Torch, Campfire, Hearth
static constexpr const char* kKindNames[kNumKinds] = { "Candle", "Torch", "Campfire", "Hearth" };

// Matches VolumetricFire.hlsl FireCB (std140 layout) + camera basis for Oblivion's NiCamera.
struct FireCB
{
    float CamDir[4];     // xyz forward, w near
    float CamUp[4];      // xyz up, w far
    float CamRight[4];   // xyz right, w unused
    float Frustum[4];    // left, right, bottom, top (tan half-FOV at z=1)
    float Viewport[4];   // vpX, vpY, vpW, vpH in FULL-RES RT pixels
    float BoxCenter[4];  // xyz camera-relative bottom-center, w = yaw cos
    float BoxSize[4];    // xyz size (game units), w = yaw sin
    float VolRes[4];     // xyz voxels, w = source cm per game unit
    float Screen[4];     // xy = full-res RT size, zw = half-res RT size
    float P0[4];         // FlameGain, Emission, ShapePow, Intensity
    float P1[4];         // FlamePeak, CoreBoost, RemapRamp, GradEnd
    float P2[4];         // SharpFlames, SharpTemp, SharpSmoke, SharpMip
    float P3[4];         // SmokeAbsorb, SmokeAlbedo, SmokeAmbient, FlameAbsorb
    float P4[4];         // ScatterGain, ScatterMip, ShadowDensity, ShadowSteps
    float P5[4];         // ScatterColour rgb, ShadowVox
    float P6[4];         // StepVox, MaxSteps, DensityPeak, SmokeClear
    float P7[4];         // Yellow, CoreKnee, YellowLo, YellowHi
    float P8[4];         // x = highlight limit (0 = none), yzw = tint
    float P9[4];         // x = top fade start, y = smoke scale, zw = fade
    float P10[4];        // CoolAbsorb, CoolLo, CoolHi, max mip lod
    float P11[4];        // x = plain look, y = depth scale (2 = half res), z = frame blend, w = noise frame
    float Lean[4];       // xyz = velocity/wind lean vector, w = 1 if depth bound
    float Grad[16][4];   // x = t, yzw = linear rgb
    float Misc[4];       // x = gradient stops, y = frame blend, z = unused, w = noise frame
};

// Push constants for full-res CompositePS joint bilateral upsample (96 bytes <= 128).
struct CompositePC
{
    float camDir[4];    // xyz forward, w near
    float camUp[4];     // xyz up, w far
    float camRight[4];  // xyz right, w hasDepth (0/1)
    float frustum[4];   // left, right, bottom, top
    float viewport[4];  // vpX, vpY, vpW, vpH in full-res pixels
    float screen[4];    // xy full-res size, zw half-res size
};
static_assert(sizeof(CompositePC) <= 128, "CompositePC must fit in 128 bytes");

struct FireLookPreset
{
    float flameGain, emission, shapePow, intensity;
    float coreBoost, remapRamp, gradEnd;
    float sharpFlames, sharpTemp, sharpSmoke, sharpMip;
    float smokeAbsorb, smokeAlbedo, smokeAmbient, flameAbsorb;
    float scatterGain, scatterMip, shadowDensity, shadowSteps;
    float scatterCol[3], shadowVox;
    float stepVox, maxSteps, smokeClear;
    float yellow, coreKnee, yellowLo, yellowHi;
    float rolloffLimit;
    float topFadeStart, smokeScaleInterior, smokeScaleExterior;
    float coolAbsorb, coolLo, coolHi;
    float plainLook;
    float voxelCmScale; // maps game units -> source cm for emission/absorption
};

// Exact VolumetricFireCS 13-stop EmberGen gradient (sRGB 0..255 from Campfire/Hearth/Torch.json).
static const float kEmberGenGradSRGB[13][4] = {
    { 0.000f,  71.0f,  25.0f,  0.0f },
    { 0.042f, 247.0f,  86.0f,  0.0f },
    { 0.110f, 232.0f,  90.0f, 25.0f },
    { 0.184f, 203.0f,  92.0f, 35.0f },
    { 0.280f, 219.0f, 101.0f, 34.0f },
    { 0.393f, 237.0f, 110.0f, 31.0f },
    { 0.506f, 254.0f, 118.0f, 28.0f },
    { 0.605f, 222.0f, 143.0f, 60.0f },
    { 0.701f, 254.0f, 186.0f, 92.0f },
    { 0.788f, 232.0f, 164.0f, 88.0f },
    { 0.901f, 198.0f, 126.0f, 81.0f },
    { 0.958f, 138.0f,  88.0f, 56.0f },
    { 1.000f,  49.0f,  30.0f, 19.0f },
};

static inline float SrgbToLinear(float v)
{
    v = std::max(0.0f, std::min(1.0f, v / 255.0f));
    return v <= 0.04045f ? v / 12.92f : powf((v + 0.055f) / 1.055f, 2.4f);
}

// Per-kind looks calibrated for Oblivion's HDR bloom from ApocryphaRealm/VolumetricFireCS JSON configs.
static const FireLookPreset kPresets[kNumKinds] = {
    // 0: Candle (derived from Torch.json: calm, zero smoke, crisp tiny golden teardrop)
    {
        /* flameGain, emission, shapePow, intensity */ 1.65f, 1.75f, 1.50f, 3.20f,
        /* coreBoost, remapRamp, gradEnd */            0.45f, 0.52f, 0.85f,
        /* sharpF, sharpT, sharpS, sharpMip */         1.60f, 0.00f, 0.00f, 1.20f,
        /* smokeAbs, smokeAlb, smokeAmb, flameAbs */   0.00f, 0.25f, 0.30f, 0.05f,
        /* scatterGain, scatterMip, shDens, shSteps */ 1.40f, 2.80f, 0.00f, 0.0f,
        /* scatterCol, shadowVox */                    { 1.0f, 0.54f, 0.18f }, 6.0f,
        /* stepVox, maxSteps, smokeClear */            1.00f, 72.0f, 0.0f,
        /* yellow, coreKnee, yellowLo, yellowHi */     0.60f, 0.06f, 0.18f, 0.45f,
        /* rolloffLimit */                             4.00f,
        /* topFadeStart, smokeInt, smokeExt */         0.68f, 0.0f, 0.0f,
        /* coolAbs, coolLo, coolHi */                  0.08f, 0.05f, 0.30f,
        /* plainLook */                                0.0f,
        /* voxelCmScale */                             1.15f,
    },
    // 1: Torch / Lantern / Wall Sconce (Torch.json — rich amber/orange curls inside cages)
    {
        /* flameGain, emission, shapePow, intensity */ 1.50f, 1.15f, 2.05f, 1.85f,
        /* coreBoost, remapRamp, gradEnd */            0.25f, 0.58f, 0.85f,
        /* sharpF, sharpT, sharpS, sharpMip */         3.00f, 0.00f, 1.50f, 1.40f,
        /* smokeAbs, smokeAlb, smokeAmb, flameAbs */   0.35f, 0.25f, 0.30f, 0.16f,
        /* scatterGain, scatterMip, shDens, shSteps */ 2.40f, 3.30f, 1.00f, 3.0f,
        /* scatterCol, shadowVox */                    { 1.0f, 0.42f, 0.12f }, 8.0f,
        /* stepVox, maxSteps, smokeClear */            1.25f, 84.0f, 2.0f,
        /* yellow, coreKnee, yellowLo, yellowHi */     0.45f, 0.12f, 0.20f, 0.45f,
        /* rolloffLimit */                             2.60f,
        /* topFadeStart, smokeInt, smokeExt */         0.62f, 0.40f, 0.85f,
        /* coolAbs, coolLo, coolHi */                  0.32f, 0.05f, 0.32f,
        /* plainLook */                                0.0f,
        /* voxelCmScale */                             0.24f,
    },
    // 2: Campfire / Open Fire (Campfire.json — golden-yellow core with crisp orange/crimson tongues)
    {
        /* flameGain, emission, shapePow, intensity */ 1.25f, 1.05f, 2.00f, 0.68f,
        /* coreBoost, remapRamp, gradEnd */            0.32f, 0.62f, 0.85f,
        /* sharpF, sharpT, sharpS, sharpMip */         3.00f, 0.00f, 1.50f, 1.40f,
        /* smokeAbs, smokeAlb, smokeAmb, flameAbs */   0.38f, 0.22f, 0.28f, 0.22f,
        /* scatterGain, scatterMip, shDens, shSteps */ 2.40f, 3.30f, 1.00f, 3.0f,
        /* scatterCol, shadowVox */                    { 1.0f, 0.45f, 0.14f }, 8.0f,
        /* stepVox, maxSteps, smokeClear */            0.95f, 112.0f, 2.0f,
        /* yellow, coreKnee, yellowLo, yellowHi */     0.48f, 0.25f, 0.20f, 0.45f,
        /* rolloffLimit */                             2.25f,
        /* topFadeStart, smokeInt, smokeExt */         0.60f, 0.50f, 1.00f,
        /* coolAbs, coolLo, coolHi */                  0.35f, 0.05f, 0.34f,
        /* plainLook */                                0.0f,
        /* voxelCmScale */                             0.13f,
    },
    // 3: Hearth / Fireplace (Hearth.json — bright golden wood-fire core seated inside stone opening)
    {
        /* flameGain, emission, shapePow, intensity */ 1.30f, 1.16f, 1.95f, 1.02f,
        /* coreBoost, remapRamp, gradEnd */            0.38f, 0.58f, 0.85f,
        /* sharpF, sharpT, sharpS, sharpMip */         3.00f, 0.00f, 1.50f, 1.40f,
        /* smokeAbs, smokeAlb, smokeAmb, flameAbs */   0.36f, 0.22f, 0.28f, 0.18f,
        /* scatterGain, scatterMip, shDens, shSteps */ 2.50f, 3.30f, 1.00f, 3.0f,
        /* scatterCol, shadowVox */                    { 1.0f, 0.46f, 0.14f }, 8.0f,
        /* stepVox, maxSteps, smokeClear */            0.90f, 112.0f, 2.0f,
        /* yellow, coreKnee, yellowLo, yellowHi */     0.52f, 0.20f, 0.20f, 0.45f,
        /* rolloffLimit */                             2.85f,
        /* topFadeStart, smokeInt, smokeExt */         0.58f, 0.40f, 0.85f,
        /* coolAbs, coolLo, coolHi */                  0.32f, 0.05f, 0.34f,
        /* plainLook */                                0.0f,
        /* voxelCmScale */                             0.14f,
    },
};

// Fullscreen triangle VS (used by both MainPS and CompositePS; scissor restricts to fire box).
const char* kFullTriVS = R"GLSL(
#version 450
void main()
{
    vec2 uv = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(uv * vec2(2.0, 2.0) - vec2(1.0, 1.0), 0.0, 1.0);
}
)GLSL";

// Direct GLSL 450 port of VolumetricFire.hlsl MainPS (GPL-3.0, CS PR #3366).
// Outputs premultiplied (L, 1 - T) so hardware ONE, ONE_MINUS_SRC_ALPHA blending
// composes multiple overlapping fires back-to-front cleanly on the half-res target.
const char* kVfMainFS = R"GLSL(
#version 450
layout(set = 0, binding = 0) uniform sampler2D uDepthTex;
layout(set = 0, binding = 1) uniform FireCB {
    vec4 CamDir;
    vec4 CamUp;
    vec4 CamRight;
    vec4 Frustum;
    vec4 Viewport;
    vec4 BoxCenter;
    vec4 BoxSize;
    vec4 VolRes;
    vec4 Screen;
    vec4 P0;
    vec4 P1;
    vec4 P2;
    vec4 P3;
    vec4 P4;
    vec4 P5;
    vec4 P6;
    vec4 P7;
    vec4 P8;
    vec4 P9;
    vec4 P10;
    vec4 P11;
    vec4 Lean;
    vec4 Grad[16];
    vec4 Misc;
} cb;

layout(set = 1, binding = 0) uniform sampler3D uVolCurr;
layout(set = 1, binding = 1) uniform sampler3D uVolNext;

layout(location = 0) out vec4 outFire;

float InterleavedGradientNoise(vec2 p, float frame)
{
    p += 5.588238 * mod(frame, 64.0);
    return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715))));
}

vec3 FireGradient(float u)
{
    vec3 c = cb.Grad[0].yzw;
    int n = int(cb.Misc.x);
    for (int i = 1; i < 16; ++i)
    {
        if (i >= n)
            break;
        if (u > cb.Grad[i - 1].x)
            c = mix(cb.Grad[i - 1].yzw, cb.Grad[i].yzw,
                    clamp((u - cb.Grad[i - 1].x) / max(1e-4, cb.Grad[i].x - cb.Grad[i - 1].x), 0.0, 1.0));
    }
    return c;
}

float Sharpen(float v, float vBlur, float amount)
{
    return max(0.0, v + amount * (v - vBlur));
}

vec4 Fetch(vec3 uvw, float mip)
{
    return mix(textureLod(uVolCurr, uvw, mip), textureLod(uVolNext, uvw, mip), cb.Misc.y);
}

vec4 FetchLight(vec3 uvw, float mip)
{
    return textureLod(uVolCurr, uvw, mip);
}

vec3 Rolloff(vec3 L, float limit, float a_white)
{
    float m = max(L.r, max(L.g, L.b));
    if (limit <= 0.0 || m <= 1e-6)
        return L;
    float k = limit * (1.0 - exp(-m / limit)) / m;
    vec3 graded = L * k;
    return mix(graded, vec3(max(graded.r, max(graded.g, graded.b))), a_white * (1.0 - k));
}

float Temperature(vec4 s) { return s.r; }
float Flames(vec4 s)      { return s.g * s.g * cb.P1.x; }
float Smoke(vec4 s)       { return s.b * s.b * cb.P6.z; }

float ReadSceneDist(vec2 fullPix, vec3 rayDir)
{
    if (cb.Lean.w < 0.5)
        return 1e9;
    ivec2 ds = textureSize(uDepthTex, 0);
    ivec2 px = clamp(ivec2(fullPix), ivec2(0), ds - ivec2(1));
    float d = texelFetch(uDepthTex, px, 0).r;
    if (d >= 0.999999)
        return 1e9;
    float nearP = cb.CamDir.w;
    float farP = cb.CamUp.w;
    float zView = (nearP * farP) / max(farP - d * (farP - nearP), 1e-4);
    return zView / max(dot(rayDir, cb.CamDir.xyz), 1e-4);
}

void main()
{
    // pix is in half-resolution render target coordinates; scale by P11.y (2.0) to full-res.
    vec2 pix = gl_FragCoord.xy;
    vec2 fullPix = pix * cb.P11.y;
    vec2 uv = (fullPix - cb.Viewport.xy) / max(cb.Viewport.zw, vec2(1.0));
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0)
        discard;

    float fx = mix(cb.Frustum.x, cb.Frustum.y, uv.x);
    float fy = mix(cb.Frustum.w, cb.Frustum.z, uv.y);
    vec3 dir = normalize(cb.CamDir.xyz + cb.CamRight.xyz * fx + cb.CamUp.xyz * fy);
    float sceneDist = ReadSceneDist(fullPix, dir);

    // Transform camera origin (0,0,0 relative to camera) and ray into box uvw (yaw undone, bottom-center).
    float cy = cb.BoxCenter.w, sy = cb.BoxSize.w;
    vec3 rel = -cb.BoxCenter.xyz;
    vec3 Ou = vec3(( cy * rel.x + sy * rel.y) / cb.BoxSize.x + 0.5,
                   (-sy * rel.x + cy * rel.y) / cb.BoxSize.y + 0.5,
                   rel.z / cb.BoxSize.z);
    vec3 Du = vec3(( cy * dir.x + sy * dir.y) / cb.BoxSize.x,
                   (-sy * dir.x + cy * dir.y) / cb.BoxSize.y,
                   dir.z / cb.BoxSize.z);
    Du += 1e-9 * (step(vec3(0.0), Du) * 2.0 - 1.0);
    vec3 invDu = 1.0 / Du;
    vec3 ta = (vec3(0.0) - Ou) * invDu;
    vec3 tb = (vec3(1.0) - Ou) * invDu;
    vec3 tlo = min(ta, tb), thi = max(ta, tb);
    float tIn = max(max(tlo.x, tlo.y), max(tlo.z, cb.CamDir.w));
    float tOut = min(min(min(thi.x, thi.y), thi.z), sceneDist);
    if (tOut <= tIn)
        discard;

    float minVox = min(cb.BoxSize.x / cb.VolRes.x, min(cb.BoxSize.y / cb.VolRes.y, cb.BoxSize.z / cb.VolRes.z));
    float dt = cb.P6.x * max(minVox, 0.05);
    float tanHalfV = max(abs(cb.Frustum.w - cb.Frustum.z) * 0.5, 1e-3);
    float pixelUnits = (2.0 * tanHalfV) / max(cb.Screen.w, 1.0);
    float lod = clamp(log2(max(tIn, 1.0) * pixelUnits / max(minVox, 1e-3)), 0.0, min(cb.P10.w, 1.5));
    float plain = cb.P11.x;

    // Velocity lean (for carried torches).
    vec3 leanLocal = vec3(cy * cb.Lean.x + sy * cb.Lean.y,
                         -sy * cb.Lean.x + cy * cb.Lean.y,
                          cb.Lean.z) / max(cb.BoxSize.xyz, vec3(1e-3));

    float T = 1.0;
    vec3 L = vec3(0.0);
    float t = tIn + dt * InterleavedGradientNoise(pix, cb.Misc.w);
    int maxSteps = int(cb.P6.y);
    float voxCm = cb.VolRes.w;
    vec3 downUVW = vec3(0.0, 0.0, -1.0 / cb.VolRes.z);
    float shadowStepCm = cb.P5.w * voxCm * cb.BoxSize.z / cb.VolRes.z;

    for (int i = 0; i < 128; ++i)
    {
        if (i >= maxSteps || t >= tOut)
            break;
        vec3 uvw = Ou + Du * t;
        uvw -= leanLocal * (uvw.z * uvw.z);
        if (any(lessThan(uvw, vec3(0.0))) || any(greaterThan(uvw, vec3(1.0))))
        {
            t += dt;
            continue;
        }
        vec4 s0 = Fetch(uvw, lod);
        if (s0.g + s0.b <= 0.004)
        {
            t += 3.0 * dt; // empty air skip
            continue;
        }
        float dtCm = dt * voxCm;
        vec4 s1 = Fetch(uvw, lod + cb.P2.w);

        float topFade = mix(1.0 - smoothstep(cb.P9.x, 1.0, uvw.z), 1.0, plain);
        vec2 side = min(uvw.xy, 1.0 - uvw.xy);
        vec3 texel = 0.55 * exp2(lod) / cb.VolRes.xyz;
        float edge = smoothstep(0.0, 0.06 + texel.x, side.x) *
                     smoothstep(0.0, 0.06 + texel.y, side.y) *
                     smoothstep(0.0, 0.20 + texel.z, 1.0 - uvw.z);

        float flBlur = Flames(s1) * cb.P0.x;
        float soft = 0.35;
        float fl = Sharpen(Flames(s0) * cb.P0.x, flBlur, cb.P2.x * mix(1.0, smoothstep(0.02, 0.30, flBlur), soft)) * edge;
        float tk = Sharpen(Temperature(s0), Temperature(s1), cb.P2.y);
        float u = pow(clamp(tk, 0.0, 1.0), cb.P1.z) * cb.P1.w;

        vec3 col = FireGradient(u);
        col.g = max(col.g, mix(col.g, 0.6 * col.r, cb.P7.x * smoothstep(cb.P7.z, cb.P7.w, u)));

        float cool = 1.0 - smoothstep(0.04, 0.22, u);
        col = mix(col, vec3(0.22, 0.09, 0.03), 0.7 * cool * (1.0 - plain));
        float coolFade = mix(1.0, 0.2, cool * smoothstep(0.22, 0.45, uvw.z) * (1.0 - plain));
        vec3 ef = col * pow(max(fl, 0.0), mix(cb.P0.z, min(cb.P0.z, 1.2), soft * smoothstep(0.25, 0.75, uvw.z))) *
                  cb.P0.y * topFade * coolFade;

        ef *= 1.0 / (1.0 + cb.P7.y * max(ef.r, max(ef.g, ef.b)));
        ef *= 1.0 + cb.P1.y * smoothstep(0.35, 0.75, u) * (1.0 - smoothstep(0.12, 0.45, uvw.z));

        float d = Sharpen(Smoke(s0), Smoke(s1), cb.P2.z) * (1.0 / (1.0 + cb.P6.w * fl)) * cb.P9.y * topFade * edge;
        float coolAbsorb = 1.0 - smoothstep(cb.P10.y, max(cb.P10.y + 1e-3, cb.P10.z), u);
        float sigma = d * cb.P3.x + fl * (cb.P3.w + cb.P10.x * coolAbsorb) * topFade;
        float tr = exp(-sigma * dtCm);
        vec3 ls = vec3(0.0);
        if (d * cb.P3.x > 1e-5)
        {
            float flB = Flames(FetchLight(uvw, cb.P4.y)) * cb.P0.x;
            float occ = 0.0;
            for (int k = 1; k <= 4; ++k)
            {
                if (float(k) > cb.P4.w)
                    break;
                occ += Smoke(FetchLight(clamp(uvw + downUVW * (cb.P5.w * float(k)), 0.0, 1.0), 1.0));
            }
            float shadow = exp(-cb.P4.z * cb.P3.x * occ * shadowStepCm);
            ls = cb.P3.y * (cb.P3.z + cb.P5.rgb * flB * cb.P4.x * shadow);
        }
        L += T * (ef * dtCm + ls * (1.0 - tr));
        T *= tr;
        if (T < 0.01)
        {
            T = 0.0;
            break;
        }
        t += dt;
    }

    L *= cb.P0.w * cb.P8.yzw;
    L = Rolloff(L, cb.P8.x, 0.3);
    float alpha = clamp(1.0 - T, 0.0, 1.0);
    if (alpha < 1e-4 && max(L.r, max(L.g, L.b)) < 1e-5)
        discard;
    outFire = vec4(L, alpha);
}
)GLSL";

// Direct GLSL 450 port of VolumetricFire.hlsl CompositePS:
// 4-tap joint bilateral depth upsample from half-res RT onto full-res scene RT.
const char* kVfCompositeFS = R"GLSL(
#version 450
layout(set = 0, binding = 0) uniform sampler2D uDepthTex;
layout(set = 0, binding = 1) uniform sampler2D uFireTex;

layout(push_constant) uniform CompPC {
    vec4 camDir;
    vec4 camUp;
    vec4 camRight;
    vec4 frustum;
    vec4 viewport;
    vec4 screen; // xy = full-res, zw = half-res
} pc;

layout(location = 0) out vec4 outColor;

float SceneDistance(ivec2 pix)
{
    if (pc.camRight.w < 0.5)
        return 100.0;
    ivec2 ds = textureSize(uDepthTex, 0);
    ivec2 p = clamp(pix, ivec2(0), ds - ivec2(1));
    float d = texelFetch(uDepthTex, p, 0).r;
    if (d >= 0.999999)
        return 1e7;
    vec2 uv = (vec2(p) + 0.5 - pc.viewport.xy) / max(pc.viewport.zw, vec2(1.0));
    float fx = mix(pc.frustum.x, pc.frustum.y, uv.x);
    float fy = mix(pc.frustum.w, pc.frustum.z, uv.y);
    vec3 dir = normalize(pc.camDir.xyz + pc.camRight.xyz * fx + pc.camUp.xyz * fy);
    float nearP = pc.camDir.w;
    float farP = pc.camUp.w;
    float zView = (nearP * farP) / max(farP - d * (farP - nearP), 1e-4);
    return zView / max(dot(dir, pc.camDir.xyz), 1e-4);
}

void main()
{
    vec2 pix = gl_FragCoord.xy;
    float refDist = SceneDistance(ivec2(pix));
    vec2 halfPix = pix * 0.5 - 0.5;
    ivec2 base = ivec2(floor(halfPix));
    vec2 f = halfPix - vec2(base);
    const ivec2 off[4] = ivec2[4](ivec2(0, 0), ivec2(1, 0), ivec2(0, 1), ivec2(1, 1));
    float bil[4] = float[4]((1.0 - f.x) * (1.0 - f.y), f.x * (1.0 - f.y), (1.0 - f.x) * f.y, f.x * f.y);

    ivec2 halfMax = max(ivec2(pc.screen.zw) - ivec2(1), ivec2(0));
    ivec2 fullMax = max(ivec2(pc.screen.xy) - ivec2(1), ivec2(0));

    vec4 sum = vec4(0.0);
    float wSum = 0.0;
    vec4 nearest = vec4(0.0);
    float nearestDelta = 1e9;
    for (int i = 0; i < 4; ++i)
    {
        ivec2 tap = clamp(base + off[i], ivec2(0), halfMax);
        float tapDist = SceneDistance(min(tap * 2 + ivec2(1), fullMax));
        float delta = abs(refDist - tapDist) / max(refDist, 1e-3);
        vec4 val = texelFetch(uFireTex, tap, 0);
        if (delta < nearestDelta)
        {
            nearestDelta = delta;
            nearest = val;
        }
        float w = bil[i] * (delta < 0.03 ? 1.0 : 0.0);
        sum += w * val;
        wSum += w;
    }
    vec4 fire = wSum > 1e-4 ? sum / wSum : nearest;
    if (fire.a < 1e-4 && max(fire.r, max(fire.g, fire.b)) < 1e-5)
        discard;
    outColor = fire;
}
)GLSL";

static std::string MakeMsaaDepthShader(const char* src)
{
    std::string s = src;
    const std::string fromDecl = "uniform sampler2D uDepthTex;";
    const std::string toDecl = "uniform sampler2DMS uDepthTex;";
    size_t p = s.find(fromDecl);
    if (p != std::string::npos)
        s.replace(p, fromDecl.size(), toDecl);
    // sampler2DMS textureSize takes no LOD argument!
    const std::string fromSize = "textureSize(uDepthTex, 0)";
    const std::string toSize = "textureSize(uDepthTex)";
    while ((p = s.find(fromSize)) != std::string::npos)
        s.replace(p, fromSize.size(), toSize);
    const std::string fromFetch = "float d = texelFetch(uDepthTex, px, 0).r;";
    const std::string toFetch =
        "int ns = max(textureSamples(uDepthTex), 1);\n"
        "    float d = texelFetch(uDepthTex, px, 0).r;\n"
        "    for (int si = 1; si < ns; ++si) d = min(d, texelFetch(uDepthTex, px, si).r);";
    p = s.find(fromFetch);
    if (p != std::string::npos)
        s.replace(p, fromFetch.size(), toFetch);
    const std::string fromFetch2 = "float d = texelFetch(uDepthTex, p, 0).r;";
    const std::string toFetch2 =
        "int ns = max(textureSamples(uDepthTex), 1);\n"
        "    float d = texelFetch(uDepthTex, p, 0).r;\n"
        "    for (int si = 1; si < ns; ++si) d = min(d, texelFetch(uDepthTex, p, si).r);";
    p = s.find(fromFetch2);
    if (p != std::string::npos)
        s.replace(p, fromFetch2.size(), toFetch2);
    return s;
}

static bool IsFloatFormat(VkFormat f)
{
    return f == VK_FORMAT_R16G16B16A16_SFLOAT || f == VK_FORMAT_R32G32B32A32_SFLOAT ||
           f == VK_FORMAT_B10G11R11_UFLOAT_PACK32;
}

static void DestroyImageAndView(VmaAllocator alloc, VkDevice dev, GpuImage& img, VkImageView& view)
{
    if (view) { vkDestroyImageView(dev, view, 0); view = VK_NULL_HANDLE; }
    if (img.image) { vmaDestroyImage(alloc, img.image, img.alloc); img = GpuImage(); }
}

static bool CreateDepthCopy(VmaAllocator alloc, VkDevice dev, uint32_t w, uint32_t h, VkFormat fmt,
                            uint32_t samples, GpuImage& outImg, VkImageView& outView)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent = { w, h, 1 };
    ci.mipLevels = 1;
    ci.arrayLayers = 1;
    ci.samples = (VkSampleCountFlagBits)(samples > 1 ? samples : 1);
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VmaAllocationCreateInfo ai = {};
    ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    if (vmaCreateImage(alloc, &ci, &ai, &outImg.image, &outImg.alloc, 0) != VK_SUCCESS)
        return false;
    outImg.format = fmt;
    outImg.aspect = VK_IMAGE_ASPECT_DEPTH_BIT;
    outImg.type = VK_IMAGE_TYPE_2D;
    outImg.viewType = VK_IMAGE_VIEW_TYPE_2D;
    outImg.usage = ci.usage;
    outImg.width = w; outImg.height = h; outImg.depth = 1;
    outImg.levels = 1; outImg.layers = 1;
    outImg.samples = samples > 1 ? samples : 1;
    outImg.layout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    vi.image = outImg.image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1 };
    if (vkCreateImageView(dev, &vi, 0, &outView) != VK_SUCCESS)
    {
        vmaDestroyImage(alloc, outImg.image, outImg.alloc);
        outImg = GpuImage();
        return false;
    }
    return true;
}

static bool CreateColorRT(VmaAllocator alloc, VkDevice dev, uint32_t w, uint32_t h, VkFormat fmt,
                          GpuImage& outImg, VkImageView& outView)
{
    VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    ci.imageType = VK_IMAGE_TYPE_2D;
    ci.format = fmt;
    ci.extent = { w, h, 1 };
    ci.mipLevels = 1;
    ci.arrayLayers = 1;
    ci.samples = VK_SAMPLE_COUNT_1_BIT;
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VmaAllocationCreateInfo ai = {};
    ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    if (vmaCreateImage(alloc, &ci, &ai, &outImg.image, &outImg.alloc, 0) != VK_SUCCESS)
        return false;
    outImg.format = fmt;
    outImg.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    outImg.type = VK_IMAGE_TYPE_2D;
    outImg.viewType = VK_IMAGE_VIEW_TYPE_2D;
    outImg.usage = ci.usage;
    outImg.width = w; outImg.height = h; outImg.depth = 1;
    outImg.levels = 1; outImg.layers = 1; outImg.samples = 1;
    outImg.layout = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    vi.image = outImg.image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
    if (vkCreateImageView(dev, &vi, 0, &outView) != VK_SUCCESS)
    {
        vmaDestroyImage(alloc, outImg.image, outImg.alloc);
        outImg = GpuImage();
        return false;
    }
    return true;
}

static bool ProjectBoxRect(const RealFireAnchor& a, const RealFireFrame& kFrame,
                           float vpX, float vpY, float vpW, float vpH,
                           uint32_t rtW, uint32_t rtH,
                           int32_t& outX0, int32_t& outY0, int32_t& outX1, int32_t& outY1)
{
    float L = kFrame.frustum[0], Rfr = kFrame.frustum[1];
    float B = kFrame.frustum[2], T = kFrame.frustum[3];
    float nearP = kFrame.frustum[4];
    float invRmL = 1.0f / std::max(Rfr - L, 1e-4f);
    float invTmB = 1.0f / std::max(T - B, 1e-4f);

    float cy = cosf(a.yaw), sy = sinf(a.yaw);
    float hx = a.size[0] * 0.5f, hy = a.size[1] * 0.5f, hz = a.size[2];
    float lMinX = std::min(0.0f, a.lean[0]), lMaxX = std::max(0.0f, a.lean[0]);
    float lMinY = std::min(0.0f, a.lean[1]), lMaxY = std::max(0.0f, a.lean[1]);
    float lMinZ = std::min(0.0f, a.lean[2]), lMaxZ = std::max(0.0f, a.lean[2]);

    float ax0 = 1e9f, ay0 = 1e9f, ax1 = -1e9f, ay1 = -1e9f;
    for (int c = 0; c < 8; ++c)
    {
        float lx = (c & 1) ? hx : -hx;
        float ly = (c & 2) ? hy : -hy;
        float lz = (c & 4) ? hz : 0.0f;
        float px = a.pos[0] + (cy * lx - sy * ly) + ((c & 4) ? lMaxX : lMinX);
        float py = a.pos[1] + (sy * lx + cy * ly) + ((c & 4) ? lMaxY : lMinY);
        float pz = a.pos[2] + lz + ((c & 4) ? lMaxZ : lMinZ);
        float vz = px * kFrame.camDir[0] + py * kFrame.camDir[1] + pz * kFrame.camDir[2];
        if (vz <= nearP * 1.05f)
        {
            outX0 = 0; outY0 = 0; outX1 = (int32_t)rtW; outY1 = (int32_t)rtH;
            return true;
        }
        float vx = px * kFrame.camRight[0] + py * kFrame.camRight[1] + pz * kFrame.camRight[2];
        float vy = px * kFrame.camUp[0] + py * kFrame.camUp[1] + pz * kFrame.camUp[2];
        float ndcX = (2.0f * vx - (Rfr + L) * vz) * invRmL / vz;
        float ndcY = (2.0f * vy - (T + B) * vz) * invTmB / vz;
        float sx = vpX + (ndcX * 0.5f + 0.5f) * vpW;
        float sy2 = vpY + (0.5f - ndcY * 0.5f) * vpH;
        ax0 = std::min(ax0, sx); ax1 = std::max(ax1, sx);
        ay0 = std::min(ay0, sy2); ay1 = std::max(ay1, sy2);
    }
    if (ax1 < 0.0f || ay1 < 0.0f || ax0 >= (float)rtW || ay0 >= (float)rtH)
        return false;
    outX0 = std::max(0, (int32_t)floorf(ax0) - 6);
    outY0 = std::max(0, (int32_t)floorf(ay0) - 6);
    outX1 = std::min((int32_t)rtW, (int32_t)ceilf(ax1) + 6);
    outY1 = std::min((int32_t)rtH, (int32_t)ceilf(ay1) + 6);
    return outX1 > outX0 && outY1 > outY0;
}

static std::string ExeDir()
{
    char buf[MAX_PATH] = {};
    GetModuleFileNameA(0, buf, MAX_PATH);
    std::string p(buf);
    size_t s = p.find_last_of("\\/");
    return s != std::string::npos ? p.substr(0, s) : std::string(".");
}

struct VolumePack
{
    bool loaded = false;
    uint32_t frames = 0, nx = 0, ny = 0, nz = 0, mips = 0;
    float flamePeak = 1.0f, densPeak = 0.1f, tempPeak = 1.0f, fps = 24.0f;
    std::vector<GpuImage> imgs;
    std::vector<VkImageView> views;
    std::vector<VkDescriptorSet> sets; // static (frame, nextFrame) pairs!
};

}  // namespace

struct RealFireState
{
    bool failed = false;
    bool ready = false;
    bool volumesUploaded = false;

    VkShaderModule vs = VK_NULL_HANDLE;
    VkShaderModule fsMain = VK_NULL_HANDLE;
    VkShaderModule fsMainMS = VK_NULL_HANDLE;
    VkShaderModule fsComp = VK_NULL_HANDLE;
    VkShaderModule fsCompMS = VK_NULL_HANDLE;

    VkDescriptorSetLayout setLayoutMain0 = VK_NULL_HANDLE; // depth + dynamic FireCB
    VkDescriptorSetLayout setLayoutVol1  = VK_NULL_HANDLE; // uVolCurr + uVolNext
    VkDescriptorSetLayout setLayoutComp0 = VK_NULL_HANDLE; // depth + halfRes fire
    VkPipelineLayout pipeLayoutMain = VK_NULL_HANDLE;
    VkPipelineLayout pipeLayoutComp = VK_NULL_HANDLE;

    VkDescriptorPool descPool = VK_NULL_HANDLE;
    VkDescriptorSet setMain0 = VK_NULL_HANDLE;
    VkDescriptorSet setMain0MS = VK_NULL_HANDLE;
    VkDescriptorSet setComp0 = VK_NULL_HANDLE;
    VkDescriptorSet setComp0MS = VK_NULL_HANDLE;

    VkSampler depthSampler = VK_NULL_HANDLE;
    VkSampler volSampler = VK_NULL_HANDLE;
    VkSampler fireSampler = VK_NULL_HANDLE;

    std::unordered_map<uint64_t, VkPipeline> mainPipes;
    std::unordered_map<uint64_t, VkPipeline> compPipes;

    // Dynamic FireCB ring buffer (kFrames * kMaxAnchors slots).
    GpuBuffer cbBuf;
    uint8_t* cbMapped = nullptr;
    uint32_t cbStride = 0;

    // Baked 3D volume packs (Candle, Torch, Campfire, Hearth).
    VolumePack packs[kNumKinds];
    std::vector<GpuBuffer> pendingStaging; // freed after upload completes

    // Half-resolution offscreen fire RT (R16G16B16A16_SFLOAT, 1x MSAA).
    GpuImage halfRT;
    VkImageView halfRTView = VK_NULL_HANDLE;
    uint32_t halfW = 0, halfH = 0;

    // Depth copies (1x or MSAA).
    GpuImage depthCopy;
    VkImageView depthCopyView = VK_NULL_HANDLE;
    GpuImage depthCopyMS;
    VkImageView depthCopyMSView = VK_NULL_HANDLE;
    GpuImage dummyDepth;
    VkImageView dummyDepthView = VK_NULL_HANDLE;
    uint32_t lastDepthW = 0, lastDepthH = 0, lastDepthSamples = 0;
    VkFormat lastDepthFmt = VK_FORMAT_UNDEFINED;
    bool mainBoundToCopy = false, mainMSBoundToCopy = false;
    bool compBoundToCopy = false, compMSBoundToCopy = false;
    bool dummyBound = false;
    uint32_t uploadFrame = 0;

    // GPU timing.
    VkQueryPool tsPool = VK_NULL_HANDLE;
    bool tsValid[kFrames] = {};
    double tsSumMs = 0.0;
    uint32_t tsSamples = 0;
    double copyPctSum = 0.0;
    uint32_t logFrames = 0;
    uint32_t frameIdx = 0;
};

void VulkanDevice::DestroyRealFire()
{
    if (!m_pRealFire)
        return;
    RealFireState* s = m_pRealFire;
    for (uint32_t k = 0; k < kNumKinds; ++k)
    {
        for (size_t i = 0; i < s->packs[k].imgs.size(); ++i)
            DestroyImageAndView(m_hAllocator, m_hDevice, s->packs[k].imgs[i], s->packs[k].views[i]);
    }
    for (auto& b : s->pendingStaging)
        DestroyBuffer(b);
    s->pendingStaging.clear();
    DestroyBuffer(s->cbBuf);
    DestroyImageAndView(m_hAllocator, m_hDevice, s->halfRT, s->halfRTView);
    DestroyImageAndView(m_hAllocator, m_hDevice, s->depthCopy, s->depthCopyView);
    DestroyImageAndView(m_hAllocator, m_hDevice, s->depthCopyMS, s->depthCopyMSView);
    DestroyImageAndView(m_hAllocator, m_hDevice, s->dummyDepth, s->dummyDepthView);
    if (s->tsPool) vkDestroyQueryPool(m_hDevice, s->tsPool, 0);
    for (auto& kv : s->mainPipes) vkDestroyPipeline(m_hDevice, kv.second, 0);
    for (auto& kv : s->compPipes) vkDestroyPipeline(m_hDevice, kv.second, 0);
    if (s->depthSampler) vkDestroySampler(m_hDevice, s->depthSampler, 0);
    if (s->volSampler) vkDestroySampler(m_hDevice, s->volSampler, 0);
    if (s->fireSampler) vkDestroySampler(m_hDevice, s->fireSampler, 0);
    if (s->pipeLayoutMain) vkDestroyPipelineLayout(m_hDevice, s->pipeLayoutMain, 0);
    if (s->pipeLayoutComp) vkDestroyPipelineLayout(m_hDevice, s->pipeLayoutComp, 0);
    if (s->descPool) vkDestroyDescriptorPool(m_hDevice, s->descPool, 0);
    if (s->setLayoutMain0) vkDestroyDescriptorSetLayout(m_hDevice, s->setLayoutMain0, 0);
    if (s->setLayoutVol1) vkDestroyDescriptorSetLayout(m_hDevice, s->setLayoutVol1, 0);
    if (s->setLayoutComp0) vkDestroyDescriptorSetLayout(m_hDevice, s->setLayoutComp0, 0);
    if (s->vs) vkDestroyShaderModule(m_hDevice, s->vs, 0);
    if (s->fsMain) vkDestroyShaderModule(m_hDevice, s->fsMain, 0);
    if (s->fsMainMS) vkDestroyShaderModule(m_hDevice, s->fsMainMS, 0);
    if (s->fsComp) vkDestroyShaderModule(m_hDevice, s->fsComp, 0);
    if (s->fsCompMS) vkDestroyShaderModule(m_hDevice, s->fsCompMS, 0);
    delete s;
    m_pRealFire = nullptr;
    s_bRealFireReady.store(false, std::memory_order_release);
}

void VulkanDevice::W_RenderVolumetricFires(const RealFireFrame& kFrame)
{
    if (!GetRealFireMode() || !kFrame.anchorCount || !m_apRT[0] || !m_apRT[0]->m_pStorage->hasImage)
        return;

    if (!m_pRealFire)
        m_pRealFire = new RealFireState();
    RealFireState* s = m_pRealFire;
    if (s->failed)
        return;

    if (!s->ready)
    {
        std::vector<uint32_t> vsSpv, fsMainSpv, fsMainMsSpv, fsCompSpv, fsCompMsSpv;
        std::string err;
        if (!m_kCompiler.Compile(kFullTriVS, false, "VfCS_FullTriVS_v1", vsSpv, err))
        { Log("RealFire: VS compile failed: %s", err.c_str()); s->failed = true; return; }
        if (!m_kCompiler.Compile(kVfMainFS, true, "VfCS_MainFS_v2", fsMainSpv, err))
        { Log("RealFire: MainFS compile failed: %s", err.c_str()); s->failed = true; return; }
        if (!m_kCompiler.Compile(MakeMsaaDepthShader(kVfMainFS), true, "VfCS_MainFS_MS_v2", fsMainMsSpv, err))
        { Log("RealFire: MainFS_MS compile failed: %s", err.c_str()); fsMainMsSpv.clear(); }
        if (!m_kCompiler.Compile(kVfCompositeFS, true, "VfCS_CompFS_v1", fsCompSpv, err))
        { Log("RealFire: CompFS compile failed: %s", err.c_str()); s->failed = true; return; }
        if (!m_kCompiler.Compile(MakeMsaaDepthShader(kVfCompositeFS), true, "VfCS_CompFS_MS_v1", fsCompMsSpv, err))
        { Log("RealFire: CompFS_MS compile failed: %s", err.c_str()); fsCompMsSpv.clear(); }

        auto mkMod = [&](const std::vector<uint32_t>& spv) -> VkShaderModule {
            if (spv.empty()) return VK_NULL_HANDLE;
            VkShaderModuleCreateInfo sm = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
            sm.codeSize = spv.size() * 4;
            sm.pCode = spv.data();
            VkShaderModule m = VK_NULL_HANDLE;
            vkCreateShaderModule(m_hDevice, &sm, 0, &m);
            return m;
        };
        s->vs = mkMod(vsSpv);
        s->fsMain = mkMod(fsMainSpv);
        s->fsMainMS = mkMod(fsMainMsSpv);
        s->fsComp = mkMod(fsCompSpv);
        s->fsCompMS = mkMod(fsCompMsSpv);
        if (!s->vs || !s->fsMain || !s->fsComp)
        { s->failed = true; return; }

        // Descriptor set layouts.
        {
            VkDescriptorSetLayoutBinding b[2] = {};
            b[0] = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            b[1] = { 1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            VkDescriptorSetLayoutCreateInfo li = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
            li.bindingCount = 2; li.pBindings = b;
            vkCreateDescriptorSetLayout(m_hDevice, &li, 0, &s->setLayoutMain0);
        }
        {
            VkDescriptorSetLayoutBinding b[2] = {};
            b[0] = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            b[1] = { 1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            VkDescriptorSetLayoutCreateInfo li = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
            li.bindingCount = 2; li.pBindings = b;
            vkCreateDescriptorSetLayout(m_hDevice, &li, 0, &s->setLayoutVol1);
        }
        {
            VkDescriptorSetLayoutBinding b[2] = {};
            b[0] = { 0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            b[1] = { 1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0 };
            VkDescriptorSetLayoutCreateInfo li = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
            li.bindingCount = 2; li.pBindings = b;
            vkCreateDescriptorSetLayout(m_hDevice, &li, 0, &s->setLayoutComp0);
        }

        // Pipeline layouts.
        {
            VkDescriptorSetLayout sls[2] = { s->setLayoutMain0, s->setLayoutVol1 };
            VkPipelineLayoutCreateInfo pl = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
            pl.setLayoutCount = 2; pl.pSetLayouts = sls;
            vkCreatePipelineLayout(m_hDevice, &pl, 0, &s->pipeLayoutMain);
        }
        {
            VkPushConstantRange pr = { VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(CompositePC) };
            VkPipelineLayoutCreateInfo pl = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
            pl.setLayoutCount = 1; pl.pSetLayouts = &s->setLayoutComp0;
            pl.pushConstantRangeCount = 1; pl.pPushConstantRanges = &pr;
            vkCreatePipelineLayout(m_hDevice, &pl, 0, &s->pipeLayoutComp);
        }

        // Descriptor pool (4 static sets + up to 256 volume pair sets).
        VkDescriptorPoolSize ps[2] = {
            { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 600 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 8 },
        };
        VkDescriptorPoolCreateInfo dp = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        dp.maxSets = 264; dp.poolSizeCount = 2; dp.pPoolSizes = ps;
        vkCreateDescriptorPool(m_hDevice, &dp, 0, &s->descPool);

        // Allocate main0 / comp0 sets (1x & MSAA).
        VkDescriptorSetLayout lMain[2] = { s->setLayoutMain0, s->setLayoutMain0 };
        VkDescriptorSet sMain[2] = {};
        VkDescriptorSetAllocateInfo da = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
        da.descriptorPool = s->descPool; da.descriptorSetCount = 2; da.pSetLayouts = lMain;
        vkAllocateDescriptorSets(m_hDevice, &da, sMain);
        s->setMain0 = sMain[0]; s->setMain0MS = sMain[1];

        VkDescriptorSetLayout lComp[2] = { s->setLayoutComp0, s->setLayoutComp0 };
        VkDescriptorSet sComp[2] = {};
        da.pSetLayouts = lComp;
        vkAllocateDescriptorSets(m_hDevice, &da, sComp);
        s->setComp0 = sComp[0]; s->setComp0MS = sComp[1];

        // Samplers.
        VkSamplerCreateInfo sci = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        sci.magFilter = VK_FILTER_NEAREST; sci.minFilter = VK_FILTER_NEAREST;
        sci.addressModeU = sci.addressModeV = sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        vkCreateSampler(m_hDevice, &sci, 0, &s->depthSampler);
        vkCreateSampler(m_hDevice, &sci, 0, &s->fireSampler);

        VkSamplerCreateInfo vsci = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        vsci.magFilter = VK_FILTER_LINEAR; vsci.minFilter = VK_FILTER_LINEAR;
        vsci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        vsci.addressModeU = vsci.addressModeV = vsci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        vsci.maxLod = 8.0f;
        vkCreateSampler(m_hDevice, &vsci, 0, &s->volSampler);

        // Dynamic FireCB uniform ring buffer.
        VkPhysicalDeviceProperties props = {};
        vkGetPhysicalDeviceProperties(m_hPhysical, &props);
        uint32_t align = (uint32_t)std::max<VkDeviceSize>(props.limits.minUniformBufferOffsetAlignment, 64);
        s->cbStride = ((uint32_t)sizeof(FireCB) + align - 1) & ~(align - 1);
        size_t cbBytes = (size_t)s->cbStride * kFrames * RealFireFrame::kMaxAnchors;
        if (!CreateBuffer(cbBytes, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, true, s->cbBuf))
        { Log("RealFire: FireCB buffer alloc failed"); s->failed = true; return; }
        s->cbMapped = s->cbBuf.mapped;

        // Bind FireCB dynamic buffer to both Main0 sets.
        VkDescriptorBufferInfo bi = { s->cbBuf.buffer, 0, sizeof(FireCB) };
        VkWriteDescriptorSet wb[2] = {};
        wb[0].sType = wb[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        wb[0].dstSet = s->setMain0;   wb[0].dstBinding = 1; wb[0].descriptorCount = 1;
        wb[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC; wb[0].pBufferInfo = &bi;
        wb[1].dstSet = s->setMain0MS; wb[1].dstBinding = 1; wb[1].descriptorCount = 1;
        wb[1].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC; wb[1].pBufferInfo = &bi;
        vkUpdateDescriptorSets(m_hDevice, 2, wb, 0, 0);

        // GPU timestamp query pool.
        VkQueryPoolCreateInfo qp = { VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO };
        qp.queryType = VK_QUERY_TYPE_TIMESTAMP;
        qp.queryCount = kFrames * 2;
        if (vkCreateQueryPool(m_hDevice, &qp, 0, &s->tsPool) != VK_SUCCESS)
            s->tsPool = VK_NULL_HANDLE;

        // Dummy 1x1 depth fallback.
        CreateDepthCopy(m_hAllocator, m_hDevice, 1, 1, VK_FORMAT_D32_SFLOAT, 1, s->dummyDepth, s->dummyDepthView);

        s->ready = true;
    }

    // Must close any active dynamic render pass before barriers, copies, or opening halfRT pass.
    EndRendering();

    VkCommandBuffer hCmd = MainCmd();
    uint32_t fi = m_uiFrame % kFrames;

    // Upload the 4 .vf3d fluid fire volumes once on first active frame.
    if (!s->volumesUploaded)
    {
        if (s->dummyDepth.image)
            Transition(hCmd, s->dummyDepth, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        auto loadPack = [&](uint32_t kindIdx, VolumePack& pack) -> bool {
            // Cross-platform forward-slash lookup: optional env override, CWD, ExeDir, and lowercase fallback.
            std::vector<std::string> candidates;
            if (const char* envDir = getenv("VK_RHI_REAL_FIRE_DIR"))
                if (*envDir)
                    candidates.push_back(std::string(envDir) + "/" + kKindNames[kindIdx] + "/volume.vf3d");
            std::string rel = std::string("Data/Shaders/VolumetricFire/") + kKindNames[kindIdx] + "/volume.vf3d";
            candidates.push_back(rel);
            candidates.push_back(ExeDir() + "/" + rel);
            std::string relLower = std::string("data/shaders/volumetricfire/") + kKindNames[kindIdx] + "/volume.vf3d";
            candidates.push_back(relLower);
            candidates.push_back(ExeDir() + "/" + relLower);
            FILE* fp = nullptr;
            std::string found;
            for (const std::string& cand : candidates)
            {
                fp = fopen(cand.c_str(), "rb");
                if (fp) { found = cand; break; }
            }
            if (!fp)
            {
                Log("RealFire: volume pack missing: %s (set VK_RHI_REAL_FIRE_DIR or place packs under Data/Shaders/VolumetricFire/)", rel.c_str());
                return false;
            }
            uint32_t hdr[8] = {};
            float peaks[4] = {};
            if (fread(hdr, 4, 8, fp) != 8 || hdr[0] != kVfMagic || hdr[1] != 1 || hdr[2] == 0 ||
                fread(peaks, 4, 4, fp) != 4)
            {
                fclose(fp);
                Log("RealFire: invalid vf3d header: %s", found.c_str());
                return false;
            }
            pack.frames = hdr[2];
            pack.nx = hdr[3]; pack.ny = hdr[4]; pack.nz = hdr[5];
            pack.mips = std::max(1u, hdr[6]);
            pack.flamePeak = std::max(peaks[0], 1e-4f);
            pack.densPeak  = std::max(peaks[1], 1e-5f);
            pack.tempPeak  = std::max(peaks[2], 1e-4f);
            pack.fps       = std::max(peaks[3], 1.0f);

            long dataPos = ftell(fp);
            fseek(fp, 0, SEEK_END);
            long fileSize = ftell(fp);
            fseek(fp, dataPos, SEEK_SET);
            size_t dataBytes = (size_t)std::max(0L, fileSize - dataPos);
            std::vector<uint8_t> raw(dataBytes);
            if (fread(raw.data(), 1, dataBytes, fp) != dataBytes)
            {
                fclose(fp);
                Log("RealFire: short read on %s", found.c_str());
                return false;
            }
            fclose(fp);

            GpuBuffer stg;
            if (!CreateBuffer(dataBytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, true, stg))
            {
                Log("RealFire: staging alloc failed for %s (%.1f MB)", kKindNames[kindIdx], dataBytes / 1048576.0);
                return false;
            }
            memcpy(stg.mapped, raw.data(), dataBytes);
            s->pendingStaging.push_back(stg);

            pack.imgs.resize(pack.frames);
            pack.views.resize(pack.frames, VK_NULL_HANDLE);
            size_t off = 0;

            for (uint32_t f = 0; f < pack.frames; ++f)
            {
                VkImageCreateInfo ci = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
                ci.imageType = VK_IMAGE_TYPE_3D;
                ci.format = VK_FORMAT_R8G8B8A8_UNORM;
                ci.extent = { pack.nx, pack.ny, pack.nz };
                ci.mipLevels = pack.mips;
                ci.arrayLayers = 1;
                ci.samples = VK_SAMPLE_COUNT_1_BIT;
                ci.tiling = VK_IMAGE_TILING_OPTIMAL;
                ci.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
                ci.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

                VmaAllocationCreateInfo ai = {};
                ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
                if (vmaCreateImage(m_hAllocator, &ci, &ai, &pack.imgs[f].image, &pack.imgs[f].alloc, 0) != VK_SUCCESS)
                {
                    Log("RealFire: 3D image create failed (%s frame %u)", kKindNames[kindIdx], f);
                    return false;
                }
                pack.imgs[f].format = ci.format;
                pack.imgs[f].aspect = VK_IMAGE_ASPECT_COLOR_BIT;
                pack.imgs[f].type = VK_IMAGE_TYPE_3D;
                pack.imgs[f].viewType = VK_IMAGE_VIEW_TYPE_3D;
                pack.imgs[f].usage = ci.usage;
                pack.imgs[f].width = pack.nx; pack.imgs[f].height = pack.ny; pack.imgs[f].depth = pack.nz;
                pack.imgs[f].levels = pack.mips; pack.imgs[f].layers = 1; pack.imgs[f].samples = 1;
                pack.imgs[f].layout = VK_IMAGE_LAYOUT_UNDEFINED;

                Transition(hCmd, pack.imgs[f], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

                std::vector<VkBufferImageCopy> copies;
                copies.reserve(pack.mips);
                uint32_t mw = pack.nx, mh = pack.ny, md = pack.nz;
                for (uint32_t m = 0; m < pack.mips; ++m)
                {
                    size_t mBytes = (size_t)mw * mh * md * 4;
                    if (off + mBytes > dataBytes)
                        break;
                    VkBufferImageCopy c = {};
                    c.bufferOffset = off;
                    c.imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, m, 0, 1 };
                    c.imageExtent = { mw, mh, md };
                    copies.push_back(c);
                    off += mBytes;
                    mw = std::max(1u, mw / 2);
                    mh = std::max(1u, mh / 2);
                    md = std::max(1u, md / 2);
                }
                vkCmdCopyBufferToImage(hCmd, stg.buffer, pack.imgs[f].image,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                       (uint32_t)copies.size(), copies.data());
                Transition(hCmd, pack.imgs[f], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

                VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
                vi.image = pack.imgs[f].image;
                vi.viewType = VK_IMAGE_VIEW_TYPE_3D;
                vi.format = ci.format;
                vi.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, pack.mips, 0, 1 };
                if (vkCreateImageView(m_hDevice, &vi, 0, &pack.views[f]) != VK_SUCCESS)
                    return false;
            }

            pack.sets.resize(pack.frames, VK_NULL_HANDLE);
            std::vector<VkDescriptorSetLayout> layouts(pack.frames, s->setLayoutVol1);
            VkDescriptorSetAllocateInfo da = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
            da.descriptorPool = s->descPool;
            da.descriptorSetCount = pack.frames;
            da.pSetLayouts = layouts.data();
            if (vkAllocateDescriptorSets(m_hDevice, &da, pack.sets.data()) != VK_SUCCESS)
            {
                Log("RealFire: descriptor alloc failed for %s", kKindNames[kindIdx]);
                return false;
            }
            for (uint32_t f = 0; f < pack.frames; ++f)
            {
                uint32_t fn = (f + 1) % pack.frames;
                VkDescriptorImageInfo d0 = { s->volSampler, pack.views[f], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                VkDescriptorImageInfo d1 = { s->volSampler, pack.views[fn], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                VkWriteDescriptorSet ws[2] = {};
                ws[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                ws[0].dstSet = pack.sets[f]; ws[0].dstBinding = 0; ws[0].descriptorCount = 1;
                ws[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; ws[0].pImageInfo = &d0;
                ws[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
                ws[1].dstSet = pack.sets[f]; ws[1].dstBinding = 1; ws[1].descriptorCount = 1;
                ws[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; ws[1].pImageInfo = &d1;
                vkUpdateDescriptorSets(m_hDevice, 2, ws, 0, 0);
            }

            pack.loaded = true;
            Log("RealFire: loaded %s (%ux%ux%u x %u frames, %u mips, %.2f MB, peaks=%.2f/%.3f/%.2f)",
                kKindNames[kindIdx], pack.nx, pack.ny, pack.nz, pack.frames, pack.mips,
                dataBytes / 1048576.0, pack.flamePeak, pack.densPeak, pack.tempPeak);
            return true;
        };
        uint32_t loadedCount = 0;
        for (uint32_t k = 0; k < kNumKinds; ++k)
            if (loadPack(k, s->packs[k]))
                ++loadedCount;
        s->volumesUploaded = true;
        s->uploadFrame = m_uiFrame;
        if (!loadedCount)
        {
            Log("RealFire: no .vf3d packs found; disabling VolumetricFireCS pass (vanilla flames kept visible)");
            s_bRealFireReady.store(false, std::memory_order_release);
            s->failed = true;
            return;
        }
        s_bRealFireReady.store(true, std::memory_order_release);
    }
    else if (!s->pendingStaging.empty() && m_uiFrame > s->uploadFrame + kFrames + 4)
    {
        for (auto& b : s->pendingStaging)
            DestroyBuffer(b);
        s->pendingStaging.clear();
    }

    // Collect previous frame's GPU timestamp result (no CPU stall).
    if (s->tsPool && s->tsValid[fi])
    {
        uint64_t ts[2] = {};
        if (vkGetQueryPoolResults(m_hDevice, s->tsPool, fi * 2, 2, sizeof(ts), ts, sizeof(uint64_t),
                                  VK_QUERY_RESULT_64_BIT) == VK_SUCCESS && ts[1] >= ts[0])
        {
            s->tsSumMs += (double)(ts[1] - ts[0]) * m_dTimestampPeriod * 1e-6;
            ++s->tsSamples;
        }
        s->tsValid[fi] = false;
    }

    VkSurfaceObj* pRT = m_apRT[0];
    GpuImage& rtImg = pRT->m_pStorage->img;
    uint32_t rtW = rtImg.width, rtH = rtImg.height;
    VkFormat colorFmt = rtImg.format;

    float vpX = kFrame.port[0] * (float)rtW;
    float vpY = (1.0f - kFrame.port[3]) * (float)rtH;
    float vpW = (kFrame.port[1] - kFrame.port[0]) * (float)rtW;
    float vpH = (kFrame.port[3] - kFrame.port[2]) * (float)rtH;
    if (vpW <= 1.0f || vpH <= 1.0f)
    { vpX = 0.0f; vpY = 0.0f; vpW = (float)rtW; vpH = (float)rtH; }

    // Ensure half-resolution RT matches current full-res RT.
    uint32_t wantHalfW = std::max(1u, (rtW + 1) / 2);
    uint32_t wantHalfH = std::max(1u, (rtH + 1) / 2);
    if (s->halfW != wantHalfW || s->halfH != wantHalfH)
    {
        DestroyImageAndView(m_hAllocator, m_hDevice, s->halfRT, s->halfRTView);
        if (!CreateColorRT(m_hAllocator, m_hDevice, wantHalfW, wantHalfH, VK_FORMAT_R16G16B16A16_SFLOAT,
                           s->halfRT, s->halfRTView))
            return;
        s->halfW = wantHalfW; s->halfH = wantHalfH;
        // Bind halfRT to both Composite0 sets at binding 1.
        VkDescriptorImageInfo fiInfo = { s->fireSampler, s->halfRTView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
        VkWriteDescriptorSet wc[2] = {};
        wc[0].sType = wc[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        wc[0].dstSet = s->setComp0;   wc[0].dstBinding = 1; wc[0].descriptorCount = 1;
        wc[0].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; wc[0].pImageInfo = &fiInfo;
        wc[1].dstSet = s->setComp0MS; wc[1].dstBinding = 1; wc[1].descriptorCount = 1;
        wc[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; wc[1].pImageInfo = &fiInfo;
        vkUpdateDescriptorSets(m_hDevice, 2, wc, 0, 0);
    }

    // Compute tight per-anchor rects and union rect in full-res pixels.
    struct Rect4 { int32_t x0, y0, x1, y1; };
    Rect4 anchorRects[RealFireFrame::kMaxAnchors];
    bool anchorVis[RealFireFrame::kMaxAnchors] = {};
    int32_t ux0 = (int32_t)rtW, uy0 = (int32_t)rtH, ux1 = 0, uy1 = 0;
    for (uint32_t i = 0; i < kFrame.anchorCount; ++i)
    {
        if (ProjectBoxRect(kFrame.anchors[i], kFrame, vpX, vpY, vpW, vpH, rtW, rtH,
                           anchorRects[i].x0, anchorRects[i].y0, anchorRects[i].x1, anchorRects[i].y1))
        {
            anchorVis[i] = true;
            ux0 = std::min(ux0, anchorRects[i].x0); uy0 = std::min(uy0, anchorRects[i].y0);
            ux1 = std::max(ux1, anchorRects[i].x1); uy1 = std::max(uy1, anchorRects[i].y1);
        }
    }
    if (ux1 <= ux0 || uy1 <= uy0)
        return;

    // Align union rect to even pixels so half-res and full-res match cleanly.
    ux0 = std::max(0, ux0 & ~1);
    uy0 = std::max(0, uy0 & ~1);
    ux1 = std::min((int32_t)rtW, (ux1 + 3) & ~1);
    uy1 = std::min((int32_t)rtH, (uy1 + 3) & ~1);
    double copyPct = 100.0 * ((double)(ux1 - ux0) * (uy1 - uy0)) / std::max(1.0, (double)rtW * rtH);
    s->copyPctSum += copyPct;

    if (s->tsPool)
    {
        vkCmdResetQueryPool(hCmd, s->tsPool, fi * 2, 2);
        vkCmdWriteTimestamp(hCmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, s->tsPool, fi * 2);
    }

    // Copy tight union rect of scene depth for exact wall/pillar/grate/holder occlusion.
    bool hasDepth = false;
    bool useMsaaDepth = false;
    if (m_pDS && m_pDS->m_pStorage && m_pDS->m_pStorage->hasImage)
    {
        GpuImage& dsImg = m_pDS->m_pStorage->img;
        if (dsImg.width == rtW && dsImg.height == rtH)
        {
            bool wantMS = dsImg.samples > 1 && s->fsMainMS && s->fsCompMS;
            if (dsImg.samples == 1 || wantMS)
            {
                if (s->lastDepthW != rtW || s->lastDepthH != rtH ||
                    s->lastDepthFmt != dsImg.format || s->lastDepthSamples != dsImg.samples)
                {
                    DestroyImageAndView(m_hAllocator, m_hDevice, s->depthCopy, s->depthCopyView);
                    DestroyImageAndView(m_hAllocator, m_hDevice, s->depthCopyMS, s->depthCopyMSView);
                    s->lastDepthW = rtW; s->lastDepthH = rtH;
                    s->lastDepthFmt = dsImg.format; s->lastDepthSamples = dsImg.samples;
                    s->mainBoundToCopy = s->mainMSBoundToCopy = false;
                    s->compBoundToCopy = s->compMSBoundToCopy = false;
                }
                GpuImage& dstImg = wantMS ? s->depthCopyMS : s->depthCopy;
                VkImageView& dstView = wantMS ? s->depthCopyMSView : s->depthCopyView;
                if (!dstImg.image)
                    CreateDepthCopy(m_hAllocator, m_hDevice, rtW, rtH, dsImg.format, dsImg.samples, dstImg, dstView);
                if (dstImg.image)
                {
                    VkImageLayout prevLayout = dsImg.layout;
                    Transition(hCmd, dsImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
                    Transition(hCmd, dstImg, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

                    VkImageCopy region = {};
                    region.srcSubresource = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1 };
                    region.dstSubresource = { VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1 };
                    region.srcOffset = { ux0, uy0, 0 };
                    region.dstOffset = { ux0, uy0, 0 };
                    region.extent = { (uint32_t)(ux1 - ux0), (uint32_t)(uy1 - uy0), 1 };
                    vkCmdCopyImage(hCmd, dsImg.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                   dstImg.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

                    Transition(hCmd, dstImg, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    Transition(hCmd, dsImg, prevLayout);
                    dsImg.lastUse = dsImg.lastMainUse = m_uiSerial;
                    dstImg.lastUse = dstImg.lastMainUse = m_uiSerial;

                    bool& boundM = wantMS ? s->mainMSBoundToCopy : s->mainBoundToCopy;
                    bool& boundC = wantMS ? s->compMSBoundToCopy : s->compBoundToCopy;
                    VkDescriptorImageInfo dii = { s->depthSampler, dstView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
                    if (!boundM)
                    {
                        VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
                        w.dstSet = wantMS ? s->setMain0MS : s->setMain0;
                        w.dstBinding = 0; w.descriptorCount = 1;
                        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; w.pImageInfo = &dii;
                        vkUpdateDescriptorSets(m_hDevice, 1, &w, 0, 0);
                        boundM = true;
                    }
                    if (!boundC)
                    {
                        VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
                        w.dstSet = wantMS ? s->setComp0MS : s->setComp0;
                        w.dstBinding = 0; w.descriptorCount = 1;
                        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; w.pImageInfo = &dii;
                        vkUpdateDescriptorSets(m_hDevice, 1, &w, 0, 0);
                        boundC = true;
                    }
                    hasDepth = true;
                    useMsaaDepth = wantMS;
                }
            }
        }
    }
    if (!hasDepth && s->dummyDepthView && !s->dummyBound)
    {
        VkDescriptorImageInfo dii = { s->depthSampler, s->dummyDepthView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL };
        VkWriteDescriptorSet w = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
        w.dstSet = s->setMain0; w.dstBinding = 0; w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER; w.pImageInfo = &dii;
        vkUpdateDescriptorSets(m_hDevice, 1, &w, 0, 0);
        w.dstSet = s->setComp0;
        vkUpdateDescriptorSets(m_hDevice, 1, &w, 0, 0);
        s->mainBoundToCopy = false; s->compBoundToCopy = false;
        s->dummyBound = true;
    }

    // Create MainPS pipeline (half-res R16G16B16A16_SFLOAT, 1x MSAA).
    uint64_t mainKey = useMsaaDepth ? 1ull : 0ull;
    VkPipeline mainPipe = VK_NULL_HANDLE;
    auto itM = s->mainPipes.find(mainKey);
    if (itM != s->mainPipes.end()) mainPipe = itM->second;
    else
    {
        VkPipelineShaderStageCreateInfo st[2] = {};
        st[0].sType = st[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        st[0].stage = VK_SHADER_STAGE_VERTEX_BIT; st[0].module = s->vs; st[0].pName = "main";
        st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT; st[1].module = useMsaaDepth ? s->fsMainMS : s->fsMain; st[1].pName = "main";
        VkPipelineVertexInputStateCreateInfo vi = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
        VkPipelineInputAssemblyStateCreateInfo ia = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
        vp.viewportCount = 1; vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
        rs.polygonMode = VK_POLYGON_MODE_FILL; rs.cullMode = VK_CULL_MODE_NONE; rs.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo ms = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds = { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
        VkPipelineColorBlendAttachmentState cba = {};
        cba.blendEnable = VK_TRUE;
        cba.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        cba.colorBlendOp = VK_BLEND_OP_ADD;
        cba.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        cba.alphaBlendOp = VK_BLEND_OP_ADD;
        cba.colorWriteMask = 0xFu;
        VkPipelineColorBlendStateCreateInfo cb = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
        cb.attachmentCount = 1; cb.pAttachments = &cba;
        VkDynamicState dyn[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
        VkPipelineDynamicStateCreateInfo dy = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
        dy.dynamicStateCount = 2; dy.pDynamicStates = dyn;
        VkFormat halfFmt = VK_FORMAT_R16G16B16A16_SFLOAT;
        VkPipelineRenderingCreateInfo ri = { VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
        ri.colorAttachmentCount = 1; ri.pColorAttachmentFormats = &halfFmt;
        VkGraphicsPipelineCreateInfo gp = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
        gp.pNext = &ri; gp.stageCount = 2; gp.pStages = st;
        gp.pVertexInputState = &vi; gp.pInputAssemblyState = &ia;
        gp.pViewportState = &vp; gp.pRasterizationState = &rs;
        gp.pMultisampleState = &ms; gp.pDepthStencilState = &ds;
        gp.pColorBlendState = &cb; gp.pDynamicState = &dy;
        gp.layout = s->pipeLayoutMain;
        if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &gp, 0, &mainPipe) != VK_SUCCESS)
            return;
        s->mainPipes[mainKey] = mainPipe;
    }

    // Create CompositePS pipeline (full-res RT, matching RT format & sample count).
    uint64_t compKey = (uint64_t)(uint32_t)colorFmt | ((uint64_t)rtImg.samples << 32) | ((uint64_t)(useMsaaDepth ? 1 : 0) << 48);
    VkPipeline compPipe = VK_NULL_HANDLE;
    auto itC = s->compPipes.find(compKey);
    if (itC != s->compPipes.end()) compPipe = itC->second;
    else
    {
        VkPipelineShaderStageCreateInfo st[2] = {};
        st[0].sType = st[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        st[0].stage = VK_SHADER_STAGE_VERTEX_BIT; st[0].module = s->vs; st[0].pName = "main";
        st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT; st[1].module = useMsaaDepth ? s->fsCompMS : s->fsComp; st[1].pName = "main";
        VkPipelineVertexInputStateCreateInfo vi = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
        VkPipelineInputAssemblyStateCreateInfo ia = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
        vp.viewportCount = 1; vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
        rs.polygonMode = VK_POLYGON_MODE_FILL; rs.cullMode = VK_CULL_MODE_NONE; rs.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo ms = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
        ms.rasterizationSamples = (VkSampleCountFlagBits)rtImg.samples;
        VkPipelineDepthStencilStateCreateInfo ds = { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
        VkPipelineColorBlendAttachmentState cba = {};
        cba.blendEnable = VK_TRUE;
        cba.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        cba.colorBlendOp = VK_BLEND_OP_ADD;
        cba.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        cba.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        cba.alphaBlendOp = VK_BLEND_OP_ADD;
        cba.colorWriteMask = 0xFu;
        VkPipelineColorBlendStateCreateInfo cb = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
        cb.attachmentCount = 1; cb.pAttachments = &cba;
        VkDynamicState dyn[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
        VkPipelineDynamicStateCreateInfo dy = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
        dy.dynamicStateCount = 2; dy.pDynamicStates = dyn;
        VkPipelineRenderingCreateInfo ri = { VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO };
        ri.colorAttachmentCount = 1; ri.pColorAttachmentFormats = &colorFmt;
        VkGraphicsPipelineCreateInfo gp = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
        gp.pNext = &ri; gp.stageCount = 2; gp.pStages = st;
        gp.pVertexInputState = &vi; gp.pInputAssemblyState = &ia;
        gp.pViewportState = &vp; gp.pRasterizationState = &rs;
        gp.pMultisampleState = &ms; gp.pDepthStencilState = &ds;
        gp.pColorBlendState = &cb; gp.pDynamicState = &dy;
        gp.layout = s->pipeLayoutComp;
        if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &gp, 0, &compPipe) != VK_SUCCESS)
            return;
        s->compPipes[compKey] = compPipe;
        Log("RealFire: created VolumetricFireCS pipelines (RT %ux%u fmt=%d samples=%u half=%ux%u msaa=%d)",
            rtW, rtH, (int)colorFmt, rtImg.samples, s->halfW, s->halfH, useMsaaDepth ? 1 : 0);
    }

    // ---- PASS 1: Half-res volumetric raymarch (VolumetricFireCS MainPS) ----
    int32_t hx0 = std::max(0, ux0 / 2 - 1);
    int32_t hy0 = std::max(0, uy0 / 2 - 1);
    int32_t hx1 = std::min((int32_t)s->halfW, (ux1 + 1) / 2 + 1);
    int32_t hy1 = std::min((int32_t)s->halfH, (uy1 + 1) / 2 + 1);

    Transition(hCmd, s->halfRT, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo hca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    hca.imageView = s->halfRTView;
    hca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    hca.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    hca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    hca.clearValue.color.float32[0] = 0.0f;
    hca.clearValue.color.float32[1] = 0.0f;
    hca.clearValue.color.float32[2] = 0.0f;
    hca.clearValue.color.float32[3] = 0.0f;
    VkRenderingInfo hri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    // Full halfRT clear prevents stale border texels on TBDR GPUs (Apple Silicon / MoltenVK).
    hri.renderArea = { { 0, 0 }, { s->halfW, s->halfH } };
    hri.layerCount = 1; hri.colorAttachmentCount = 1; hri.pColorAttachments = &hca;
    vkCmdBeginRendering(hCmd, &hri);

    VkViewport hvp = { 0.0f, 0.0f, (float)s->halfW, (float)s->halfH, 0.0f, 1.0f };
    vkCmdSetViewport(hCmd, 0, 1, &hvp);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, mainPipe);

    VkDescriptorSet activeMain0 = useMsaaDepth ? s->setMain0MS : s->setMain0;
    float noiseFrame = (float)(++s->frameIdx & 63u);

    // Draw BACK-TO-FRONT so closer fires composite over farther fires with exact ONE, ONE_MINUS_SRC_ALPHA!
    uint32_t drawn = 0;
    for (int32_t idx = (int32_t)kFrame.anchorCount - 1; idx >= 0; --idx)
    {
        uint32_t i = (uint32_t)idx;
        if (!anchorVis[i])
            continue;
        const RealFireAnchor& a = kFrame.anchors[i];
        uint32_t kindIdx = a.kind;
        bool isArcane = (kindIdx == REAL_FIRE_ARCANE);
        if (kindIdx >= kNumKinds)
            kindIdx = REAL_FIRE_CAMPFIRE;
        if (!s->packs[kindIdx].loaded)
        {
            for (uint32_t fk = 0; fk < kNumKinds; ++fk)
                if (s->packs[fk].loaded) { kindIdx = fk; break; }
            if (!s->packs[kindIdx].loaded)
                continue;
        }
        const VolumePack& pack = s->packs[kindIdx];
        const FireLookPreset& pr = kPresets[kindIdx];

        float framePos = fmodf(kFrame.time * pack.fps + a.phase * (float)pack.frames, (float)pack.frames);
        if (framePos < 0.0f) framePos += (float)pack.frames;
        uint32_t f0 = ((uint32_t)framePos) % pack.frames;
        float blend = framePos - floorf(framePos);

        uint32_t cbOff = (fi * RealFireFrame::kMaxAnchors + i) * s->cbStride;
        FireCB* cb = (FireCB*)(s->cbMapped + cbOff);
        memset(cb, 0, sizeof(FireCB));

        cb->CamDir[0] = kFrame.camDir[0]; cb->CamDir[1] = kFrame.camDir[1]; cb->CamDir[2] = kFrame.camDir[2]; cb->CamDir[3] = kFrame.frustum[4];
        cb->CamUp[0] = kFrame.camUp[0]; cb->CamUp[1] = kFrame.camUp[1]; cb->CamUp[2] = kFrame.camUp[2]; cb->CamUp[3] = kFrame.frustum[5];
        cb->CamRight[0] = kFrame.camRight[0]; cb->CamRight[1] = kFrame.camRight[1]; cb->CamRight[2] = kFrame.camRight[2];
        cb->Frustum[0] = kFrame.frustum[0]; cb->Frustum[1] = kFrame.frustum[1]; cb->Frustum[2] = kFrame.frustum[2]; cb->Frustum[3] = kFrame.frustum[3];
        cb->Viewport[0] = vpX; cb->Viewport[1] = vpY; cb->Viewport[2] = vpW; cb->Viewport[3] = vpH;
        cb->BoxCenter[0] = a.pos[0]; cb->BoxCenter[1] = a.pos[1]; cb->BoxCenter[2] = a.pos[2]; cb->BoxCenter[3] = cosf(a.yaw);
        cb->BoxSize[0] = std::max(a.size[0], 1.0f); cb->BoxSize[1] = std::max(a.size[1], 1.0f); cb->BoxSize[2] = std::max(a.size[2], 1.0f); cb->BoxSize[3] = sinf(a.yaw);
        cb->VolRes[0] = (float)pack.nx; cb->VolRes[1] = (float)pack.ny; cb->VolRes[2] = (float)pack.nz; cb->VolRes[3] = pr.voxelCmScale;
        cb->Screen[0] = (float)rtW; cb->Screen[1] = (float)rtH; cb->Screen[2] = (float)s->halfW; cb->Screen[3] = (float)s->halfH;

        cb->P0[0] = pr.flameGain; cb->P0[1] = pr.emission; cb->P0[2] = pr.shapePow; cb->P0[3] = pr.intensity * a.intensity;
        cb->P1[0] = pack.flamePeak; cb->P1[1] = pr.coreBoost; cb->P1[2] = pr.remapRamp; cb->P1[3] = pr.gradEnd;
        cb->P2[0] = pr.sharpFlames; cb->P2[1] = pr.sharpTemp; cb->P2[2] = pr.sharpSmoke; cb->P2[3] = pr.sharpMip;
        cb->P3[0] = pr.smokeAbsorb; cb->P3[1] = pr.smokeAlbedo; cb->P3[2] = pr.smokeAmbient; cb->P3[3] = pr.flameAbsorb;
        cb->P4[0] = pr.scatterGain; cb->P4[1] = pr.scatterMip; cb->P4[2] = pr.shadowDensity; cb->P4[3] = pr.shadowSteps;
        cb->P5[0] = pr.scatterCol[0]; cb->P5[1] = pr.scatterCol[1]; cb->P5[2] = pr.scatterCol[2]; cb->P5[3] = pr.shadowVox;
        cb->P6[0] = pr.stepVox; cb->P6[1] = pr.maxSteps; cb->P6[2] = pack.densPeak; cb->P6[3] = pr.smokeClear;
        cb->P7[0] = pr.yellow; cb->P7[1] = pr.coreKnee; cb->P7[2] = pr.yellowLo; cb->P7[3] = pr.yellowHi;
        cb->P8[0] = IsFloatFormat(colorFmt) ? pr.rolloffLimit : 1.0f;
        cb->P8[1] = a.color[0]; cb->P8[2] = a.color[1]; cb->P8[3] = a.color[2];
        if (isArcane)
        {
            cb->P5[0] = 0.25f; cb->P5[1] = 0.55f; cb->P5[2] = 1.0f;
        }
        bool isInterior = (a.flags & 2u) != 0;
        cb->P9[0] = pr.topFadeStart; cb->P9[1] = isInterior ? pr.smokeScaleInterior : pr.smokeScaleExterior;
        cb->P10[0] = pr.coolAbsorb; cb->P10[1] = pr.coolLo; cb->P10[2] = pr.coolHi; cb->P10[3] = (float)(pack.mips > 1 ? pack.mips - 1 : 0);
        cb->P11[0] = pr.plainLook; cb->P11[1] = 2.0f; // half-resolution factor
        cb->Lean[0] = a.lean[0]; cb->Lean[1] = a.lean[1]; cb->Lean[2] = a.lean[2]; cb->Lean[3] = hasDepth ? 1.0f : 0.0f;
        for (int g = 0; g < 13; ++g)
        {
            cb->Grad[g][0] = kEmberGenGradSRGB[g][0];
            if (isArcane)
            {
                // Arcane fire: crisp cyan/cobalt/violet blackbody shift
                float t = kEmberGenGradSRGB[g][0];
                cb->Grad[g][1] = t * t * 0.35f;
                cb->Grad[g][2] = 0.18f + t * 0.65f;
                cb->Grad[g][3] = 0.55f + t * 0.45f;
            }
            else
            {
                cb->Grad[g][1] = SrgbToLinear(kEmberGenGradSRGB[g][1]);
                cb->Grad[g][2] = SrgbToLinear(kEmberGenGradSRGB[g][2]);
                cb->Grad[g][3] = SrgbToLinear(kEmberGenGradSRGB[g][3]);
            }
        }
        cb->Misc[0] = 13.0f; cb->Misc[1] = blend; cb->Misc[3] = noiseFrame;

        int32_t ax0 = std::max(hx0, anchorRects[i].x0 / 2 - 1);
        int32_t ay0 = std::max(hy0, anchorRects[i].y0 / 2 - 1);
        int32_t ax1 = std::min(hx1, (anchorRects[i].x1 + 1) / 2 + 1);
        int32_t ay1 = std::min(hy1, (anchorRects[i].y1 + 1) / 2 + 1);
        if (ax1 <= ax0 || ay1 <= ay0)
            continue;
        VkRect2D sc = { { ax0, ay0 }, { (uint32_t)(ax1 - ax0), (uint32_t)(ay1 - ay0) } };
        vkCmdSetScissor(hCmd, 0, 1, &sc);
        vkCmdBindDescriptorSets(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s->pipeLayoutMain,
                                0, 1, &activeMain0, 1, &cbOff);
        vkCmdBindDescriptorSets(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s->pipeLayoutMain,
                                1, 1, &pack.sets[f0], 0, 0);
        vkCmdDraw(hCmd, 3, 1, 0, 0);
        ++drawn;
    }

    vkCmdEndRendering(hCmd);

    // ---- PASS 2: Full-res joint bilateral depth upsample (VolumetricFireCS CompositePS) ----
    Transition(hCmd, s->halfRT, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    Transition(hCmd, rtImg, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    rtImg.lastUse = rtImg.lastMainUse = m_uiSerial;

    VkRenderingAttachmentInfo fca = { VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO };
    fca.imageView = pRT->AttachmentView();
    fca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    fca.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    fca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo fri = { VK_STRUCTURE_TYPE_RENDERING_INFO };
    fri.renderArea = { { ux0, uy0 }, { (uint32_t)(ux1 - ux0), (uint32_t)(uy1 - uy0) } };
    fri.layerCount = 1; fri.colorAttachmentCount = 1; fri.pColorAttachments = &fca;
    vkCmdBeginRendering(hCmd, &fri);

    VkViewport fvp = { 0.0f, 0.0f, (float)rtW, (float)rtH, 0.0f, 1.0f };
    VkRect2D fsc = { { ux0, uy0 }, { (uint32_t)(ux1 - ux0), (uint32_t)(uy1 - uy0) } };
    vkCmdSetViewport(hCmd, 0, 1, &fvp);
    vkCmdSetScissor(hCmd, 0, 1, &fsc);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, compPipe);
    VkDescriptorSet activeComp0 = useMsaaDepth ? s->setComp0MS : s->setComp0;
    vkCmdBindDescriptorSets(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s->pipeLayoutComp, 0, 1, &activeComp0, 0, 0);

    CompositePC cpc = {};
    cpc.camDir[0] = kFrame.camDir[0]; cpc.camDir[1] = kFrame.camDir[1]; cpc.camDir[2] = kFrame.camDir[2]; cpc.camDir[3] = kFrame.frustum[4];
    cpc.camUp[0] = kFrame.camUp[0]; cpc.camUp[1] = kFrame.camUp[1]; cpc.camUp[2] = kFrame.camUp[2]; cpc.camUp[3] = kFrame.frustum[5];
    cpc.camRight[0] = kFrame.camRight[0]; cpc.camRight[1] = kFrame.camRight[1]; cpc.camRight[2] = kFrame.camRight[2]; cpc.camRight[3] = hasDepth ? 1.0f : 0.0f;
    cpc.frustum[0] = kFrame.frustum[0]; cpc.frustum[1] = kFrame.frustum[1]; cpc.frustum[2] = kFrame.frustum[2]; cpc.frustum[3] = kFrame.frustum[3];
    cpc.viewport[0] = vpX; cpc.viewport[1] = vpY; cpc.viewport[2] = vpW; cpc.viewport[3] = vpH;
    cpc.screen[0] = (float)rtW; cpc.screen[1] = (float)rtH; cpc.screen[2] = (float)s->halfW; cpc.screen[3] = (float)s->halfH;
    vkCmdPushConstants(hCmd, s->pipeLayoutComp, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(cpc), &cpc);
    vkCmdDraw(hCmd, 3, 1, 0, 0);

    vkCmdEndRendering(hCmd);

    if (s->tsPool)
    {
        vkCmdWriteTimestamp(hCmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, s->tsPool, fi * 2 + 1);
        s->tsValid[fi] = true;
    }

    // Invalidate cached pipeline/dynamic state after custom pass.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = false;
    m_bPushValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_bVBValid = false;

    if (++s->logFrames == 1 || (s->logFrames % 240) == 0)
    {
        double avgMs = s->tsSamples ? (s->tsSumMs / s->tsSamples) : -1.0;
        double avgCopyPct = s->logFrames ? (s->copyPctSum / s->logFrames) : copyPct;
        Log("RealFire(VfCS): drew %u/%u fires (RT %ux%u half=%ux%u fmt=%d depth=%d) GPU=%.3fms avgCopy=%.1f%%",
            drawn, kFrame.anchorCount, rtW, rtH, s->halfW, s->halfH, (int)colorFmt,
            hasDepth ? 1 : 0, avgMs, avgCopyPct);
        s->tsSumMs = 0.0; s->tsSamples = 0; s->copyPctSum = 0.0; s->logFrames = 1;
    }
}

}  // namespace vk
}  // namespace rhi

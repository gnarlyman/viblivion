// The render thread (Main.cpp): Swap runs on it while main goes on to the next frame.
#ifndef RENDERTHREAD_H
#define RENDERTHREAD_H
#ifdef VIBLIVION

// What main is about to change, for the wait counts and the watchdog.
enum RenderThreadTouchKind
{
    RT_TOUCH_LIGHTS,       // light lists and the geometry they light
    RT_TOUCH_LOADS,        // finished loads attaching to the scene
    RT_TOUCH_GRASS_WATER,  // grass groups, wading water
    RT_TOUCH_GENERAL,      // anything else: menus, occlusion volumes, the renderer
    RT_TOUCH_KINDS
};

// Main, before it changes state the render thread reads: waits for its frame. No-op on other threads or when idle.
void RenderThreadTouch(RenderThreadTouchKind aeKind);
// On main while the render thread draws: state it reads must be left alone or held for the next sync.
bool RenderThreadBusyOnMain();
// ShadowSceneNode::OnVisible: the scene is culled, main can go on.
void RenderThreadRelease();
extern bool g_bRtSceneCull;  // this draw is the render thread's scene cull

// Main, at each sync with the render thread idle: what main held while it drew.
void ApplyVolumeUpdates();   // BSShaderAccumulator.cpp: occlusion volume bounds
void HUDApplyIconPending();  // HUDMainMenu.cpp: effect icon times

#endif
#endif

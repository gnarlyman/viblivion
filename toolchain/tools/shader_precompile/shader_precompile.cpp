// Build-time SPIR-V for the game's shader packages, so a first launch compiles nothing.
//   shader_precompile <Data\Shaders dir> <out dir>
// Translates every vs/ps in shaderpackage*.sdp with the runtime's DxsoTranslator (default options, as
// VulkanDevice::BuildShader) and compiles it through ShaderCompiler with <out dir> as the cache, so the file names are
// the runtime cache keys. The game reads <exe dir>\VkShaders first, then its own VkShaderCache.
#include "DxsoTranslator.h"
#include "ShaderCompiler.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <thread>
#include <vector>

using namespace rhi::vk;

struct Job
{
    std::string name;
    std::vector<uint32_t> code;
};

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "usage: shader_precompile <Data\\Shaders dir> <out dir>\n");
        return 2;
    }
    std::vector<Job> jobs;
    std::error_code ec;
    for (const auto& e : std::filesystem::directory_iterator(argv[1], ec))
    {
        std::string file = e.path().filename().string();
        if (file.rfind("shaderpackage", 0) != 0 || e.path().extension() != ".sdp")
            continue;
        std::ifstream f(e.path(), std::ios::binary);
        uint32_t hdr[3];
        if (!f.read((char*)hdr, sizeof(hdr)) || hdr[0] != 0x64)
            continue;
        std::vector<char> data(hdr[2]);
        if (!f.read(data.data(), data.size()))
            continue;
        size_t off = 0;
        for (uint32_t i = 0; i < hdr[1] && off + 0x104 <= data.size(); i++)
        {
            uint32_t size;
            memcpy(&size, &data[off + 0x100], 4);
            if (off + 0x104 + size > data.size() || size < 8 || size % 4)
                break;
            Job j;
            j.name = file + ":" + std::string(&data[off], strnlen(&data[off], 0x100));
            j.code.resize(size / 4);
            memcpy(j.code.data(), &data[off + 0x104], size);
            jobs.push_back(std::move(j));
            off += 0x104 + size;
        }
    }
    ShaderCompiler compiler;
    std::string error;
    if (!compiler.Init(argv[2], error))
    {
        fprintf(stderr, "shader_precompile: %s\n", error.c_str());
        return 1;
    }
    std::atomic<size_t> next{0}, ok{0}, failed{0};
    unsigned n = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> threads;
    for (unsigned t = 0; t < n; t++)
        threads.emplace_back([&] {
            for (size_t i; (i = next++) < jobs.size();)
            {
                const Job& j = jobs[i];
                uint32_t type = j.code[0] >> 16;
                if (type != 0xFFFE && type != 0xFFFF)
                    continue;
                std::string glsl, log, terr;
                DxsoOptions opt;
                DxsoShaderInfo info;
                std::vector<uint32_t> spirv;
                size_t len = DxsoLength(j.code.data(), j.code.size());
                bool jobOk = len && TranslateDxso(j.code.data(), len, opt, glsl, info, terr) &&
                             compiler.Compile(glsl, type == 0xFFFF, j.name.c_str(), spirv, log);
                if (jobOk && type == 0xFFFF)
                {
                    const DxsoShadowRole role = ClassifyVanillaShadowPso(j.name.c_str(), j.code.data(), len);
                    if (role != DxsoShadowRole::None)
                    {
                        std::vector<uint32_t> tagged;
                        std::string enhGlsl, enhErr, enhLog;
                        DxsoShaderInfo enhInfo;
                        std::vector<uint32_t> enhSpirv;
                        jobOk = AppendDxsoShadowRoleTag(j.code.data(), len, role, tagged) &&
                                TranslateDxso(tagged.data(), tagged.size(), opt, enhGlsl, enhInfo, enhErr) &&
                                compiler.Compile(enhGlsl, true, j.name.c_str(), enhSpirv, enhLog);
                    }
                }
                if (jobOk)
                    ok++;
                else
                {
                    failed++;
                    fprintf(stderr, "failed: %s\n", j.name.c_str());
                }
            }
        });
    for (std::thread& t : threads)
        t.join();
    printf("shader_precompile: %zu shaders, %zu compiled, %zu failed\n", jobs.size(), ok.load(), failed.load());
    return failed ? 1 : 0;
}

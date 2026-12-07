// Shared includes and helpers of the Vulkan RHI backend.
#pragma once

#include "RHI/RHI.h"

#include <volk.h>

#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
#include <vk_mem_alloc.h>

#include <stdint.h>
#include <string.h>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace rhi
{
namespace vk
{

#define VK_CHECK(expr)                                                                       \
    do                                                                                       \
    {                                                                                        \
        VkResult vkCheckResult_ = (expr);                                                    \
        if (vkCheckResult_ != VK_SUCCESS)                                                    \
            ::rhi::vk::ReportVkError(#expr, vkCheckResult_, __FILE__, __LINE__);             \
    } while (0)

void ReportVkError(const char* pExpr, VkResult eResult, const char* pFile, int iLine);
const char* VkResultName(VkResult eResult);

// Reference counting shared by all backend objects.
template <class B>
class RefCounted : public B
{
public:
    RefCounted() : m_lRef(1) {}
    ULONG AddRef() override { return (ULONG)InterlockedIncrement(&m_lRef); }
    bool TryAddRef()
    {
        LONG l = m_lRef;
        while (l > 0)
        {
            LONG prev = InterlockedCompareExchange(&m_lRef, l + 1, l);
            if (prev == l)
                return true;
            l = prev;
        }
        return false;
    }
    ULONG Release() override
    {
        LONG l = InterlockedDecrement(&m_lRef);
        if (!l)
            OnFinalRelease();
        return (ULONG)l;
    }

protected:
    virtual void OnFinalRelease() { delete this; }
    volatile LONG m_lRef;
};

inline uint64_t HashBytes(const void* p, size_t n, uint64_t h = 1469598103934665603ull)
{
    const uint8_t* b = (const uint8_t*)p;
    for (size_t i = 0; i < n; i++)
    {
        h ^= b[i];
        h *= 1099511628211ull;
    }
    return h;
}

inline uint32_t AlignUp(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }
inline VkDeviceSize AlignUp64(VkDeviceSize v, VkDeviceSize a) { return (v + a - 1) & ~(a - 1); }

}  // namespace vk
}  // namespace rhi

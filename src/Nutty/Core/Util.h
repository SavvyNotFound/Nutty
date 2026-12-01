#pragma once

#include "Log.h"
#include <vulkan/vulkan.h>

#ifdef NUTTY_PLATFORM_WINDOWS
    #define NUTTY_DEBUGBREAK() __debugbreak()
#elif defined(NUTTY_PLATFORM_LINUX)
    #include <csignal>
    #define NUTTY_DEBUGBREAK() raise(SIGTRAP)
#else
    #define NUTTY_DEBUGBREAK() NUTTY_CORE_ERROR("No DebugBreak Implementation")
#endif

namespace Nutty {
template<typename... Args>
void Assert(bool condition, std::format_string<Args...> fmt, Args&&... args)
{
    if (!condition)
    {
        Log::Critical(fmt, std::forward<Args>(args)...);
        NUTTY_DEBUGBREAK();
    }
}
}
#define NUTTY_ASSERT(cond, ...)  Nutty::Assert(cond, __VA_ARGS__)

namespace Nutty {

    inline void chk(VkResult result)
    {
        NUTTY_ASSERT(result == VK_SUCCESS, "Vulkan call returned an error ({})", (int)result);
    }

}


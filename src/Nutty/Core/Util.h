#pragma once

#include "Log.h"

#include <memory>
#include <string>
#include <fstream>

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

    template <typename T>
    using Scope = std::unique_ptr<T>;
    template<typename T, typename ... Args>
    constexpr Scope<T> CreateScope(Args&& ... args)
    {
	    return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template <typename T>
    using Ref = std::shared_ptr<T>;
    template<typename T, typename ... Args>
    constexpr Ref<T> CreateRef(Args&& ... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }

    template<typename... Args>
    inline void chk(VkResult result, std::format_string<Args...> fmt = "", Args&&... args)
    {
        if (result != VK_SUCCESS)
            NUTTY_CRITICAL(fmt, std::forward<Args>(args)...);
        NUTTY_ASSERT(result == VK_SUCCESS, "Vulkan call returned an error ({})", (int)result);
    }

    inline const char* GetDebugSeverityStr(VkDebugUtilsMessageSeverityFlagBitsEXT severity)
    {
        switch (severity) {
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
            return "Verbose";

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            return "Info";

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
            return "Warning";

        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            return "Error";

        default:
            NUTTY_ASSERT(false, "Invalid severity code {}", (int)severity);
        }

        return "NO SUCH SEVERITY!";
    }

    inline const char* GetDebugType(VkDebugUtilsMessageTypeFlagsEXT type)
    {
        switch (type) {
        case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
            return "General";

        case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
            return "Validation";

        case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
            return "Performance";

#ifdef _WIN64 // doesn't work on my Linux for some reason
        case VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT:
            return "Device address binding";
#endif
        default:
            NUTTY_ASSERT(false, "Invalid type code {}", type);
        }

        return "NO SUCH TYPE!";
    }

    inline bool ReadFile(const char* filePath, std::string& outStr)
    {
        bool ret = false;

        std::ifstream file(filePath);
        NUTTY_ASSERT(file.is_open(), "Failed to open file at \"{}\" for reading.", filePath);
        std::string line;
        while (getline(file, line))
        {
            outStr.append(line);
            outStr.append("\n");
        }
        file.close();

        ret = true;
        return ret;
    }

    inline bool WriteBinaryFile(const char* filePath, const void* data, int size)
    {
        bool ret = false;

        std::ofstream file(filePath, std::ios::binary | std::ios::trunc);
        file.write((char*)data, size);

        ret = true;
        return ret;
    }

    inline char* ReadBinaryFile(const char* filePath, int* size)
    {
        std::ifstream file(filePath, std::ios::binary);

        file.seekg(0, std::ios::end);
        *size = file.tellg();
        file.seekg(0, std::ios::beg);
        char* data = nullptr;
        data = (char*)malloc(*size);
        file.read(data, *size);
        return data;
    }
}

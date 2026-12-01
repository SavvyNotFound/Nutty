#pragma once

#include <iostream>
#include <format>

#define RESET "\033[0m"

namespace Nutty {

    enum class LogLevel
    {
        Error = -1,
        Trace,
        Info,
        Warn,
        Critical
    };

    static const char* enumToString(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::Error:
                return "Error";
                break;
            case LogLevel::Trace:
                return "Trace";
                break;
            case LogLevel::Info:
                return "Info";
                break;
            case LogLevel::Warn:
                return "Warn";
                break;
            case LogLevel::Critical:
                return "Critical";
                break;
            default:
                return "Unknown Level";
                break;
        }
    }

    static const char* colorFromLevel(LogLevel level)
    {
        switch (level)
        {
            case LogLevel::Error:
                return "\033[31m";
                break;
            case LogLevel::Trace:
                return "";
                break;
            case LogLevel::Info:
                return "\033[32m";
                break;
            case LogLevel::Warn:
                return "\033[33m";
                break;
            case LogLevel::Critical:
                return "\033[31m";
                break;
            default:
                return "Unknown Level";
                break;
        }
    }

    class Log
    {
        public:
            template<typename... Args>
            static void Trace(std::format_string<Args...> fmt, Args&&... args)
            {
                LogImpl(LogLevel::Trace, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void Info(std::format_string<Args...> fmt, Args&&... args)
            {
                LogImpl(LogLevel::Info, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void Warn(std::format_string<Args...> fmt, Args&&... args)
            {
                LogImpl(LogLevel::Warn, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void Error(std::format_string<Args...> fmt, Args&&... args)
            {
                LogImpl(LogLevel::Error, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void Critical(std::format_string<Args...> fmt, Args&&... args)
            {
                LogImpl(LogLevel::Critical, fmt, std::forward<Args>(args)...);
            }
        private:
            template<typename... Args>
            static void LogImpl(LogLevel level, std::format_string<Args...> fmt, Args&&... args)
            {
                std::string location = level == LogLevel::Critical ? std::format("({}:{})\n", __FILE__, __LINE__) : "";
                std::cout << colorFromLevel(level) << "[" << enumToString(level) << "] " << location << std::format(fmt, std::forward<Args>(args)...) << RESET << std::endl;
            }
    };

}

#define NUTTY_TRACE(...)     Nutty::Log::Trace(__VA_ARGS__)
#define NUTTY_INFO(...)      Nutty::Log::Info(__VA_ARGS__)
#define NUTTY_WARN(...)      Nutty::Log::Warn(__VA_ARGS__)
#define NUTTY_ERROR(...)     Nutty::Log::Error(__VA_ARGS__)
#define NUTTY_CRITICAL(...)  Nutty::Log::Critical(__VA_ARGS__)

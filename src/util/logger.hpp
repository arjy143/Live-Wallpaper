#pragma once

#include <cstdarg>
#include <cstdio>

/* Custom logger class to avoid mutex calls from iostream */

namespace logger
{
    enum class LogLevel
    {
        DEBUG,
        INFO,
        WARN,
        ERROR
    };

    //get the actual name of the log level to be printed in each message
    inline const char* get_level_name(LogLevel level) noexcept
    {
        switch (level)
        {
            case LogLevel::DEBUG:
                return "DEBUG";
            case LogLevel::WARN:
                return "WARN";
            case LogLevel::INFO:
                return "INFO";
            case LogLevel::ERROR:
                return "ERROR";
        }

        //never hit this code path
        __builtin_unreachable();
    }

    inline void logv(LogLevel level, const char* fmt, va_list args) noexcept
    {
        std::fprintf(stderr, "[%s] ", get_level_name(level));
        std::vfprintf(stderr, fmt, args);
        std::fprintf(stderr, "\n");

    }

    //take in variadic args at position 3
    [[gnu::format(printf, 2, 3)]]
    inline void log(LogLevel level, const char* fmt, ...) noexcept
    {
        va_list args;

        //initialise the variadic argument list using the last fixed argument before the variadic arguments (fmt)
        va_start(args, fmt);
 
        logv(level, fmt, args);

        //clean up va_list object
        va_end(args);
    }

    [[gnu::format(printf, 1, 2)]]
    inline void LOG_DEBUG(const char* fmt, ...) noexcept
    {
#ifndef NDEBUG

        va_list args;

        va_start(args, fmt);

        logv(LogLevel::DEBUG, fmt, args);

        va_end(args);

#endif
    }

    [[gnu::format(printf, 1, 2)]]
    inline void LOG_INFO(const char* fmt, ...) noexcept
    {
        va_list args;

        //initialise the variadic argument list using the last fixed argument before the variadic arguments (fmt)
        va_start(args, fmt);
 
        logv(LogLevel::INFO, fmt, args);

        //clean up va_list object
        va_end(args);
    }

    [[gnu::format(printf, 1, 2)]]
    inline void LOG_WARN(const char* fmt, ...) noexcept
    {
        va_list args;

        va_start(args, fmt);

        logv(LogLevel::WARN, fmt, args);

        va_end(args);
    }

    [[gnu::format(printf, 1, 2)]]
    inline void LOG_ERROR(const char* fmt, ...) noexcept
    {
        va_list args;

        va_start(args, fmt);

        logv(LogLevel::ERROR, fmt, args);

        va_end(args);
    }


}

#pragma once
#include <iostream>

namespace slog
{

    enum class LogLevel
    {
        DEBUG,
        INFO,
        WARN,
        ERROR

    };

    class Logger
    {
    private:
        LogLevel level = LogLevel::DEBUG;

        std::string_view level_to_string(LogLevel lvl)
        {
            switch (lvl)
            {
            case LogLevel::DEBUG:
                return "DEBUG";
            case LogLevel::INFO:
                return "INFO";
            case LogLevel::WARN:
                return "WARN";
            case LogLevel::ERROR:
                return "ERROR";
            default:
                return "";
            }
        }

        std::string_view level_to_color(LogLevel lvl)
        {
            switch (lvl)
            {
            case LogLevel::DEBUG:
                return "\033[34m";
            case LogLevel::INFO:
                return "\033[32m";
            case LogLevel::WARN:
                return "\033[33m";
            case LogLevel::ERROR:
                return "\033[31m";
            default:
                return "";
            }
        }

        void logf(const char *format)
        {
            while (*format)
            {

                std::cout << *format++;
            }
        }

        template <typename T, typename... Args>
        void logf(const char *format, T &&first, Args &&...args)
        {
            while (*format)
            {
                if (*format == '{' && *(format + 1) == '}')
                {

                    std::cout << first;

                    logf(format + 2, std::forward<Args>(args)...);

                    return;
                }

                std::cout << *format++;
            }
        }

        template <typename... Args>
        void log(LogLevel messageLevel, const char *format, Args &&...args)
        {
            if (messageLevel >= level)
            {

                std::cout << level_to_color(messageLevel) << "[" << level_to_string(messageLevel) << "] ";

                logf(format, std::forward<Args>(args)...);

                std::cout
                    << "\033[0m" << std::endl;
            }
        }

    public:
        Logger()
        {
        }

        Logger(LogLevel lvl) : level(lvl)
        {
        }

        template <typename... Args>
        void debug(const char *format, Args &&...args)
        {

            log(LogLevel::DEBUG, format, std::forward<Args>(args)...);
        }

        template <typename... Args>
        void info(const char *format, Args &&...args)
        {
            log(LogLevel::INFO, format, std::forward<Args>(args)...);
        }

        template <typename... Args>
        void warn(const char *format, Args &&...args)
        {
            log(LogLevel::WARN, format, std::forward<Args>(args)...);
        }

        template <typename... Args>
        void error(const char *format, Args &&...args)
        {
            log(LogLevel::ERROR, format, std::forward<Args>(args)...);
        }
    };
};
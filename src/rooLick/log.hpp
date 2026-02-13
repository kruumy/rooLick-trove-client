#pragma once
#include <format>
#include <imgui.h>
#include <reshade.hpp>
#include <utility>

namespace rooLick::log
{
    template <typename... Args>
    inline void message(reshade::log::level level, std::format_string<Args...> fmt, Args&&... args)
    {
        auto msg = std::format(fmt, std::forward<Args>(args)...);
        reshade::log::message(level, msg.c_str());
    }

    template <typename... Args> inline void info(std::format_string<Args...> fmt, Args&&... args)
    {
        message(reshade::log::level::info, fmt, std::forward<Args>(args)...);
    }

    template <typename... Args> inline void warning(std::format_string<Args...> fmt, Args&&... args)
    {
        message(reshade::log::level::warning, fmt, std::forward<Args>(args)...);
    }

    template <typename... Args> inline void debug(std::format_string<Args...> fmt, Args&&... args)
    {
        message(reshade::log::level::debug, fmt, std::forward<Args>(args)...);
    }

    template <typename... Args> inline void error(std::format_string<Args...> fmt, Args&&... args)
    {
        message(reshade::log::level::error, fmt, std::forward<Args>(args)...);
    }
} // namespace rooLick::log

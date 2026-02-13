#pragma once
#include <Windows.h>
#include <Xinput.h>
#include <functional>
#include <type_traits>
#include <vector>

#pragma comment(lib, "Xinput.lib")

namespace rooLick::input
{
    enum class event_type
    {
        on_pressed,
        on_released,
        while_down
    };

    template <typename T>
        requires std::is_integral_v<T>
    struct binding
    {
        T key{};
        std::function<void()> fn{};
        event_type type{};
        bool prev = false;
    };

    inline std::vector<binding<int>> keyboard;
    inline std::vector<binding<int>> mouse;
    inline std::vector<binding<WORD>> gamepad;

    inline void poll_keyboard()
    {
        for (auto& b : keyboard)
        {
            const bool down = (GetAsyncKeyState(b.key) & 0x8000) != 0;

            switch (b.type)
            {
            case event_type::on_pressed:
                if (down && !b.prev)
                    b.fn();
                break;
            case event_type::on_released:
                if (!down && b.prev)
                    b.fn();
                break;
            case event_type::while_down:
                if (down)
                    b.fn();
                break;
            }

            b.prev = down;
        }
    }

    inline void poll_mouse()
    {
        for (auto& b : mouse)
        {
            const bool down = (GetAsyncKeyState(b.key) & 0x8000) != 0;

            switch (b.type)
            {
            case event_type::on_pressed:
                if (down && !b.prev)
                    b.fn();
                break;
            case event_type::on_released:
                if (!down && b.prev)
                    b.fn();
                break;
            case event_type::while_down:
                if (down)
                    b.fn();
                break;
            }

            b.prev = down;
        }
    }

    inline void poll_gamepad()
    {
        XINPUT_STATE state{};
        if (XInputGetState(0, &state) != ERROR_SUCCESS)
            return;

        for (auto& b : gamepad)
        {
            const bool down = (state.Gamepad.wButtons & b.key) != 0;

            switch (b.type)
            {
            case event_type::on_pressed:
                if (down && !b.prev)
                    b.fn();
                break;
            case event_type::on_released:
                if (!down && b.prev)
                    b.fn();
                break;
            case event_type::while_down:
                if (down)
                    b.fn();
                break;
            }

            b.prev = down;
        }
    }
} // namespace rooLick::input

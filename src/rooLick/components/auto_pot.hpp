#pragma once

#include "../trove.hpp"
#include "component.hpp"
#include <atomic>
#include <thread>
#include <winuser.h>

namespace rooLick::components
{
    const float ENERGY_THRESHHOLD = 22;

    class auto_pot final : public component
    {
      private:
        std::atomic<bool> is_pressing{false};

        // TODO refactor all this util
        bool is_game_focused()
        {
            HWND fg = GetForegroundWindow();
            if (!fg)
                return false;

            DWORD fg_pid = 0;
            GetWindowThreadProcessId(fg, &fg_pid);

            return fg_pid == GetCurrentProcessId();
        }

        void press_q_async()
        {
            static std::atomic<bool> is_pressing{false};
            if (is_pressing.exchange(true))
                return;

            std::thread([]() {
                INPUT input[2] = {};
                input[0].type = INPUT_KEYBOARD;
                input[0].ki.wScan = MapVirtualKey('Q', MAPVK_VK_TO_VSC);
                input[0].ki.dwFlags = KEYEVENTF_SCANCODE;
                input[1].type = INPUT_KEYBOARD;
                input[1].ki.wScan = MapVirtualKey('Q', MAPVK_VK_TO_VSC);
                input[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
                SendInput(1, &input[0], sizeof(INPUT));
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                SendInput(1, &input[1], sizeof(INPUT));

                is_pressing = false;
            }).detach();
        }

        void on_render(reshade::api::effect_runtime* runtime) override
        {
            if (!trove::get_player().has_value())
                return;

            if (!is_game_focused())
                return;

            float* energy = trove::get_player()->get_energy_percent();
            if (!energy)
                return;

            if (*energy < ENERGY_THRESHHOLD)
            {
                press_q_async();
            }
        }
    };

} // namespace rooLick::components
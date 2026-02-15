#pragma once
#include "input.hpp"
#include "trove.hpp"
#include <Xinput.h>
#include <consoleapi.h>
#include <imgui.h>
#include <minwindef.h>
#include <reshade.hpp>

namespace rooLick::client
{
    inline void init()
    {
        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_DPAD_UP,
                                                     []() {
                                                         trove::get_anti_knockback()->toggle();
                                                         trove::get_bypass()->toggle();
                                                         trove::get_infinite_flight()->toggle();
                                                         trove::get_jump_speed()->toggle();
                                                         trove::get_noclip_camera()->toggle();
                                                     },
                                                     input::event_type::on_pressed});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             trove::movement_speed_override = 25.0f;
                                                             trove::get_movement_speed_hook()->enable();
                                                             trove::get_noclip()->enable();
                                                         }
                                                     },
                                                     input::event_type::on_pressed});
        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         trove::get_movement_speed_hook()->disable();
                                                         trove::get_noclip()->disable();
                                                         trove::get_player()->velocity->x = 0.0f;
                                                         trove::get_player()->velocity->z = 0.0f;
                                                     },
                                                     input::event_type::on_released});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_X,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             trove::movement_speed_override = 25.0f;
                                                             trove::get_movement_speed_hook()->enable();
                                                         }
                                                     },
                                                     input::event_type::on_pressed});
        input::gamepad.emplace_back<input::binding>(
            {XINPUT_GAMEPAD_X, []() { trove::get_movement_speed_hook()->disable(); }, input::event_type::on_released});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_LEFT_THUMB,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             trove::get_player()->velocity->y = 33.0f;
                                                         }
                                                     },
                                                     input::event_type::on_pressed});

        reshade::register_event<reshade::addon_event::reshade_overlay>([](reshade::api::effect_runtime* runtime) {
            // input::poll_keyboard();
            // input::poll_mouse();
            input::poll_gamepad();
        });
        reshade::log::message(reshade::log::level::debug, "Binds loaded!");

        /*
        reshade::register_event<reshade::addon_event::reshade_overlay>(
            [](reshade::api::effect_runtime* runtime) { gui::draw(); });
            */
        reshade::log::message(reshade::log::level::debug, "Initialization done!");
    }

} // namespace rooLick::client
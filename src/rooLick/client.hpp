#pragma once
#include "esp.hpp"
#include "input.hpp"
#include "node_browser.hpp"
#include "trove.hpp"
#include "world.hpp"
#include <Xinput.h>
#include <chrono>
#include <consoleapi.h>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vec3.hpp>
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
                                                         trove::get_fast_water()->toggle();
                                                         trove::get_camera_smoothing_hook()->enabled()
                                                             ? trove::get_camera_smoothing_hook()->disable()
                                                             : trove::get_camera_smoothing_hook()->enable();
                                                     },
                                                     input::event_type::on_pressed});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             if (trove::get_movement_speed_hook().has_value())
                                                                 trove::get_movement_speed_hook()->enable();

                                                             if (trove::get_player_noclip().has_value())
                                                                 trove::get_player_noclip()->enable();

                                                             if (trove::get_noclip_camera().has_value())
                                                                 trove::get_noclip_camera()->enable();
                                                         }
                                                     },
                                                     input::event_type::on_pressed});
        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             if (trove::get_movement_speed_hook().has_value())
                                                                 trove::get_movement_speed_hook()->disable();

                                                             if (trove::get_player_noclip().has_value())
                                                                 trove::get_player_noclip()->disable();

                                                             if (trove::get_player() &&
                                                                 trove::get_player()->get_velocity())
                                                             {
                                                                 trove::get_player()->get_velocity()->x = 0.0f;
                                                                 trove::get_player()->get_velocity()->y = 0.0f;
                                                                 trove::get_player()->get_velocity()->z = 0.0f;
                                                             }
                                                             if (trove::get_noclip_camera().has_value())
                                                                 trove::get_noclip_camera()->disable();
                                                         }
                                                     },
                                                     input::event_type::on_released});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_X,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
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
                                                             trove::get_player()->get_velocity()->y = 33.0f;
                                                         }
                                                     },
                                                     input::event_type::on_pressed});

        reshade::register_event<reshade::addon_event::reshade_overlay>([](reshade::api::effect_runtime* runtime) {
            // input::poll_keyboard();
            // input::poll_mouse();
            input::poll_gamepad();
        });
        reshade::log::message(reshade::log::level::debug, "Binds loaded!");

        reshade::register_overlay("OSD", [](reshade::api::effect_runtime* runtime) {
            if (trove::get_player().has_value())
            {
                ImGui::Text("Player* = 0x%X", trove::get_player()->address);
                if (trove::get_player()->get_name())
                {
                    ImGui::Text("Player->name = %s", trove::get_player()->get_name());
                }
                if (trove::get_player()->get_health())
                {
                    ImGui::Text("Player->health = %f", *trove::get_player()->get_health());
                }
                if (trove::get_player()->get_energy_percent())
                {
                    ImGui::Text("Player->energy = %f", *trove::get_player()->get_energy_percent());
                }
                if (trove::get_player()->get_velocity())
                {
                    ImGui::Text("Player->velocity = {%f, %f, %f}", trove::get_player()->get_velocity()->x,
                                trove::get_player()->get_velocity()->y, trove::get_player()->get_velocity()->z);
                }
                if (trove::get_player()->get_position())
                {
                    ImGui::Text("Player->position = {%f, %f, %f}", trove::get_player()->get_position()->x,
                                trove::get_player()->get_position()->y, trove::get_player()->get_position()->z);
                }
                if (trove::get_player()->get_camera_v() && trove::get_player()->get_camera_h())
                {
                    ImGui::Text("Player->camera_look = {%f, %f}", *trove::get_player()->get_camera_v(),
                                *trove::get_player()->get_camera_h());
                }
                if (trove::get_player()->get_camera_position_offset())
                {
                    ImGui::Text("Player->camera_position = {%f, %f, %f}",
                                trove::get_player()->get_camera_position_offset()->x,
                                trove::get_player()->get_camera_position_offset()->y,
                                trove::get_player()->get_camera_position_offset()->z);
                }
            }
            if (trove::get_world().has_value())
            {
                auto start = std::chrono::high_resolution_clock::now();
                ImGui::Text("World* = 0x%X", trove::get_world()->address);
                ImGui::Text("World->player_count = %d", trove::get_world()->get_player_count());

                auto end = std::chrono::high_resolution_clock::now();
                double ms = std::chrono::duration<double, std::milli>(end - start).count();
                uint32_t screen_width = 0x0;
                uint32_t screen_height = 0x0;
                runtime->get_screenshot_width_and_height(&screen_width, &screen_height);
                esp::draw(screen_width, screen_height);
                ImGui::Separator();
                ImGui::Text("OSD render time: %.3f ms", ms);
            }
        });

        reshade::register_overlay(nullptr, [](reshade::api::effect_runtime* runtime) {
            static bool node_browser_open = false;
            if (ImGui::Button("Node Browser"))
                node_browser_open = !node_browser_open;

            if (node_browser_open)
                node_browser::draw(&node_browser_open);
        });

        reshade::log::message(reshade::log::level::debug, "Initialization done!");
    }

} // namespace rooLick::client
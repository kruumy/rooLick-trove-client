#pragma once
#include "entity.hpp"
#include "input.hpp"
#include "trove.hpp"
#include "world.hpp"
#include <Xinput.h>
#include <chrono>
#include <consoleapi.h>
#include <cstdint>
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
                                                         trove::get_noclip_camera()->toggle();
                                                         trove::get_fast_water()->toggle();
                                                     },
                                                     input::event_type::on_pressed});

        input::gamepad.emplace_back<input::binding>(
            {XINPUT_GAMEPAD_B,
             []() {
                 if (trove::get_jump_speed()->get_state())
                 {
                     trove::movement_speed_override = 50.0f;
                     trove::get_movement_speed_hook()->enable();
                     trove::get_noclip()->enable();

                     auto ent = trove::get_world()->get_closest_entity(trove::get_player()->get_position());
                     if (ent && ent->get_name())
                     {
                         trove::get_player()->get_position()->x = ent->get_position()->x;
                         trove::get_player()->get_position()->y = ent->get_position()->y;
                         trove::get_player()->get_position()->z = ent->get_position()->z;
                         reshade::log::message(reshade::log::level::debug, ent->get_name());
                     }
                 }
             },
             input::event_type::on_pressed});
        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         trove::get_movement_speed_hook()->disable();
                                                         trove::get_noclip()->disable();
                                                         trove::get_player()->get_velocity()->x = 0.0f;
                                                         trove::get_player()->get_velocity()->y = 0.0f;
                                                         trove::get_player()->get_velocity()->z = 0.0f;
                                                     },
                                                     input::event_type::on_released});

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_X,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             trove::movement_speed_override = 50.0f;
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
                ImGui::Text("Player* = 0x%X -> 0x%X", trove::get_player()->address,
                            *reinterpret_cast<uintptr_t*>(trove::get_player()->address));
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
            }
            if (trove::get_world().has_value())
            {
                auto start = std::chrono::high_resolution_clock::now();
                ImGui::Text("World* = 0x%X -> 0x%X", trove::get_world()->address,
                            *reinterpret_cast<uintptr_t*>(trove::get_world()->address));
                ImGui::Text("World->player_count = %d", trove::get_world()->get_player_count());

                if (trove::get_world()->get_node_info())
                {
                    ImGui::Text("World->node_info->ENTITY_BASE = 0x%X",
                                trove::get_world()->get_node_info()->ENTITY_BASE);
                    ImGui::Text("World->node_info->ENTITY_STEP = 0x%X",
                                trove::get_world()->get_node_info()->ENTITY_STEP);
                    ImGui::Text("World->node_info->ENTITY_SIZE = %d", trove::get_world()->get_node_info()->ENTITY_SIZE);
                    /*
                    trove::get_world()->iterate_entity_list([](entity ent) {
                        ImGui::Text("Entity[]* = %X", ent.address);
                        if (ent.get_position())
                        {
                            ImGui::Text("Entity[]->position = {%f, %f, %f}", ent.get_position()->x,
                                        ent.get_position()->y, ent.get_position()->z);
                        }
                        ImGui::Text("Entity[]->name = %s", ent.get_name());
                    });
                    */
                }

                auto end = std::chrono::high_resolution_clock::now();
                double ms = std::chrono::duration<double, std::milli>(end - start).count();
                ImGui::Separator();
                ImGui::Text("OSD render time: %.3f ms", ms);
            }
        });

        reshade::log::message(reshade::log::level::debug, "Initialization done!");
    }

} // namespace rooLick::client
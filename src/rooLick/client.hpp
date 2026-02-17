#pragma once
#include "entity.hpp"
#include "input.hpp"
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
    inline void draw_esp()
    {
        auto worldOpt = trove::get_world();
        auto playerOpt = trove::get_player();
        if (!worldOpt.has_value() || !playerOpt.has_value())
            return;

        rooLick::world* world = &worldOpt.value();
        rooLick::player* player = &playerOpt.value();

        int screenWidth = 2560;
        int screenHeight = 1080;

        glm::mat4* viewMatrixPtr = player->get_view_matrix();
        if (!viewMatrixPtr)
            return;

        glm::mat4 viewProj = *viewMatrixPtr;

        auto drawList = ImGui::GetBackgroundDrawList();

        world->iterate_entity_list([&](entity ent) {
            if (auto pos = ent.get_position())
            {
                glm::vec2 screen = rooLick::utils::world_to_screen(*pos, viewProj, screenWidth, screenHeight);

                // Offscreen / behind camera
                if (screen.x < 0.0f || screen.x > screenWidth || screen.y < 0.0f || screen.y > screenHeight)
                    return;

                // --- Draw filled circle ---
                float radius = 5.0f;

                drawList->AddCircleFilled(ImVec2(screen.x, screen.y), radius, IM_COL32(255, 0, 0, 255), 32);

                // --- Draw name if available ---
                const char* name = ent.get_name();
                if (name != nullptr)
                {
                    ImVec2 textSize = ImGui::CalcTextSize(name);

                    ImVec2 textPos(screen.x - textSize.x * 0.5f,         // center horizontally
                                   screen.y - radius - 5.0f - textSize.y // above circle
                    );

                    drawList->AddText(textPos, IM_COL32(0, 0, 0, 255), // black text
                                      name);
                }
            }
        });
    }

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

        input::gamepad.emplace_back<input::binding>({XINPUT_GAMEPAD_B,
                                                     []() {
                                                         if (trove::get_jump_speed()->get_state())
                                                         {
                                                             trove::movement_speed_override = 50.0f;
                                                             trove::get_movement_speed_hook()->enable();
                                                             trove::get_noclip()->enable();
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
                ImGui::Text("World* = 0x%X -> 0x%X", trove::get_world()->address,
                            *reinterpret_cast<uintptr_t*>(trove::get_world()->address));
                ImGui::Text("World->player_count = %d", trove::get_world()->get_player_count());

                auto end = std::chrono::high_resolution_clock::now();
                double ms = std::chrono::duration<double, std::milli>(end - start).count();
                draw_esp();
                ImGui::Separator();
                ImGui::Text("OSD render time: %.3f ms", ms);
            }
        });

        reshade::log::message(reshade::log::level::debug, "Initialization done!");
    }

} // namespace rooLick::client
#pragma once

#include "../trove.hpp"
#include "component.hpp"
#include "manager.hpp"
namespace rooLick::components
{
    class debug_menu final : public component
    {
        void on_render(reshade::api::effect_runtime* runtime) override
        {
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
                ImGui::Text("World* = 0x%X", trove::get_world()->address);
                if (trove::get_world()->get_player_count())
                {
                    ImGui::Text("World->player_count = %d", *trove::get_world()->get_player_count());
                }
            }
            ImGui::Text("Enabled Components: ");
            for (auto& [type, comp] : manager::registry())
            {
                if (comp && comp->get_enabled())
                {
                    ImGui::Text("%s", type.name());
                }
            }
        }
    };

} // namespace rooLick::components
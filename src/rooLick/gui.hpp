#pragma once
#include "log.hpp"
#include "patch.hpp"
#include "trove.hpp"
#include <imgui.h>
#include <optional>
#include <reshade.hpp>

namespace rooLick::gui
{
    inline bool menu_open = true;
    inline void draw()
    {
        if (!menu_open)
            return;

        ImGui::PushID("rooLick-trove-client");
        if (ImGui::Begin("rooLick-trove-client", &menu_open, ImGuiWindowFlags_AlwaysAutoResize))
        {
            static bool do_noclip = false;
            if (ImGui::Checkbox("NoClip", &do_noclip))
            {
                auto& patch = trove::get_noclip();
                if (!patch || !patch->set_state(do_noclip))
                {
                    log::error("Failed setting noclip to {}", do_noclip);
                    do_noclip = !do_noclip;
                }
            }

            if (ImGui::Button("movement"))
            {
                auto& movement = trove::get_movement_modifier();
                if (!movement.has_value())
                {
                    log::error("no move");
                }
                else
                {
                    movement->enable();
                }
            }
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::gui
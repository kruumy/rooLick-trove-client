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

            static bool movespeed_overide = false;
            if (ImGui::Checkbox("Movement Speed Override", &movespeed_overide))
            {
                std::optional<safetyhook::MidHook>& hook = trove::get_movement_speed_hook();
                if (!hook || !(movespeed_overide ? hook->enable() : hook->disable()))
                {
                    log::error("Failed setting movespeed_overide to {}", movespeed_overide);
                    movespeed_overide = !movespeed_overide;
                }
            }
            ImGui::SameLine();
            ImGui::SliderFloat("##NewMovementSpeed", &trove::movement_speed_override, 0, 50);
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::gui
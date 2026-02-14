#pragma once
#include "log.hpp"
#include "trove.hpp"
#include <imgui.h>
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
                if (!trove::noclip.set_value(do_noclip))
                {
                    log::error("Failed setting noclip to {}", do_noclip);
                    do_noclip = !do_noclip;
                }
            }

            static bool do_bypass = false;
            if (ImGui::Checkbox("Bypass", &do_bypass))
            {
                if (!trove::noclip_correction_bypass.set_value(do_bypass))
                {
                    log::error("Failed setting noclip_correction_bypass to {}", do_bypass);
                    do_bypass = !do_bypass;
                }
            }

            static bool do_jumpspeed = false;
            if (ImGui::Checkbox("Jump Speed", &do_jumpspeed))
            {
                if (!trove::jump_speed.set_value(do_jumpspeed))
                {
                    log::error("Failed setting jump_speed to {}", do_jumpspeed);
                    do_jumpspeed = !do_jumpspeed;
                }
            }
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::gui
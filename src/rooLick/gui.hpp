#pragma once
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
                trove::noclip.set_value(do_noclip);
            }

            static bool do_jumpspeed = false;
            if (ImGui::Checkbox("Jump Speed", &do_jumpspeed))
            {
            }
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::gui
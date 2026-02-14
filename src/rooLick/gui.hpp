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
                if (auto& patch = trove::get_noclip())
                {
                    patch->enable();
                }
                else
                {
                    log::error("Failed setting noclip to {}", do_noclip);
                    do_noclip = !do_noclip;
                }
            }
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::gui
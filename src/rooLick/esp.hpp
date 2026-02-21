#pragma once
#include "trove.hpp"
#include "world.hpp"
#include <imgui.h>
#include <reshade.hpp>

namespace rooLick::esp
{
    inline void draw(uint32_t screen_width, uint32_t screen_height)
    {
        if (!trove::get_player().has_value() || !trove::get_world().has_value())
            return;
        glm::mat4* view_matrix = trove::get_player()->get_view_matrix();
        if (!view_matrix)
            return;

        auto drawList = ImGui::GetBackgroundDrawList();

        trove::get_world()->iterate_entity_list([&](entity ent) {
            if (auto pos = ent.get_position())
            {
                glm::vec2 screen = rooLick::utils::world_to_screen(*pos, *view_matrix, screen_width, screen_height);

                if (screen.x < 0.0f || screen.y < 0.0f || screen.x > static_cast<float>(screen_width) ||
                    screen.y > static_cast<float>(screen_height))
                    return;

                if (ent.is_chest())
                    drawList->AddCircleFilled(ImVec2(screen.x, screen.y), 15.0f, ImColor(255, 255, 0));
                else if (ent.is_skull())
                    drawList->AddCircleFilled(ImVec2(screen.x, screen.y), 15.0f, ImColor(0, 0, 255));

                const char* name = ent.get_name();
                if (name != nullptr)
                {
                    ImVec2 textSize = ImGui::CalcTextSize(name);
                    ImVec2 textPos(screen.x - textSize.x * 0.5f, screen.y - 5.0f - textSize.y);
                    drawList->AddText(textPos, IM_COL32(0, 0, 0, 255), name);
                }
            }
        });
    }
} // namespace rooLick::esp
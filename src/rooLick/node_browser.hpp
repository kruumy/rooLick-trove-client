#pragma once
#include "trove.hpp"
#include <cstdint>
#include <imgui.h>
#include <optional>
#include <reshade.hpp>

namespace rooLick::node_browser
{
    inline void draw_node(uintptr_t node)
    {
        ImGui::PushID(reinterpret_cast<void*>(node));

        if (ImGui::TreeNodeEx(reinterpret_cast<void*>(node), ImGuiTreeNodeFlags_DefaultOpen, "Node: %X", node))
        {
            std::optional<entity> entity = world::get_entity_from_node(node);

            if (entity.has_value())
            {
                ImGui::Text("Entity Address: %X", entity->address);
                if (entity->get_name())
                {
                    ImGui::Text("Entity Name: %s", entity->get_name());
                }
                if (entity->get_position())
                {
                    const auto pos = entity->get_position();
                    ImGui::Text("Entity Position: {%f, %f, %f}", pos->x, pos->y, pos->z);
                }
                if (entity->get_level())
                {
                    ImGui::Text("Entity Level: %d", *entity->get_level());
                }
            }
            ImGui::TreePop();
        }

        ImGui::PopID();
    }

    inline void draw(bool* p_open)
    {
        ImGui::PushID("node_browser");
        ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("trove::get_world()->iterate_nodes", p_open))
        {
            trove::get_world()->iterate_nodes(&draw_node);
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::node_browser
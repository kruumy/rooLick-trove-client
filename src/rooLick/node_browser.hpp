#pragma once
#include "trove.hpp"
#include <cstdint>
#include <imgui.h>
#include <optional>
#include <reshade.hpp>
#include <string_view>

namespace rooLick::node_browser
{
    inline void draw_node(uintptr_t node, const std::string_view& filter)
    {
        if (!filter.empty())
        {
            std::optional<entity> ent = world::get_entity_from_node(node);
            if (ent.has_value() && ent->get_name())
            {
                std::string_view name{ent->get_name()};
                if (!name.contains(filter))
                    return;
            }
            else
            {
                return;
            }
        }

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
                if (entity->get_health())
                {
                    ImGui::Text("Entity Health: %f", *entity->get_health());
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
            static char filter_buf[256] = {0};
            ImGui::InputText("Search", filter_buf, sizeof(filter_buf));
            std::string_view filter{filter_buf};

            ImGui::Separator();

            ImGui::BeginChild("##node_list", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
            auto world_ptr = trove::get_world();
            if (world_ptr)
            {
                world_ptr->iterate_nodes([&](uintptr_t node) { draw_node(node, filter); });
            }
            ImGui::EndChild();
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::node_browser
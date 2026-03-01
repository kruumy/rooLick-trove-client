#pragma once
#include "entity.hpp"
#include "trove.hpp"
#include <imgui.h>
#include <optional>
#include <reshade.hpp>
#include <string_view>

namespace rooLick::node_browser
{
    inline void draw_node(const entity& ent, const std::string_view& filter)
    {
        if (!filter.empty())
        {
            if (ent.get_name())
            {
                std::string_view name{ent.get_name()};
                if (!name.contains(filter))
                    return;
            }
            else
            {
                return;
            }
        }

        ImGui::PushID(ent.address);

        if (ImGui::TreeNodeEx(&ent.address, ImGuiTreeNodeFlags_DefaultOpen, "Entity: %X", ent.address))
        {
            if (ent.get_name())
            {
                ImGui::Text("Entity Name: %s", ent.get_name());
            }
            if (ent.get_position())
            {
                const auto pos = ent.get_position();
                ImGui::Text("Entity Position: {%f, %f, %f}", pos->x, pos->y, pos->z);
            }
            if (ent.get_scale())
            {
                ImGui::Text("Entity Scale: %f", *ent.get_scale());
            }
            if (ent.get_level())
            {
                ImGui::Text("Entity Level: %d", *ent.get_level());
            }
            if (ent.get_health())
            {
                ImGui::Text("Entity Health: %f", *ent.get_health());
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
                for (const auto& ent : world_ptr->get_entity_list())
                {
                    draw_node(ent, filter);
                }
            }
            ImGui::EndChild();
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick::node_browser
#pragma once

#include "../trove.hpp"
#include "component.hpp"
#include "imgui.h"
#include <optional>
#include <vector>

namespace rooLick::components
{
    class radar_component : public component
    {
        inline static std::vector<radar_component*> radar_components;
        static void do_radar()
        {
            if (!trove::get_player().has_value() || !trove::get_world().has_value())
                return;

            std::optional<entity> entity_found =
                trove::get_world()->get_closest_entity<5.0f>(trove::get_player()->get_position(), [](const entity& e) {
                    for (auto& comp : radar_components)
                    {
                        if (comp->filter(e))
                            return true;
                    }
                    return false;
                });

            if (entity_found.has_value() && entity_found->get_position())
            {
                *trove::get_player()->get_position() = *entity_found->get_position();
            }
        }

        void on_render(reshade::api::effect_runtime* runtime) override
        {
            static int last_frame_count = 0;
            int current_frame_count = ImGui::GetFrameCount();
            if (current_frame_count != last_frame_count)
            {
                do_radar();
                last_frame_count = current_frame_count;
            }
        }

      protected:
        radar_component()
        {
            radar_components.emplace_back(this);
        }
        // TODO implement deconstructor to remove from components
        virtual bool filter(const entity& e) = 0;
    };

} // namespace rooLick::components
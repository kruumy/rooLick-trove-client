#pragma once

#include "../trove.hpp"
#include "component.hpp"
#include <optional>

namespace rooLick::components
{
    class chest_radar final : public component
    {
        void on_render(reshade::api::effect_runtime* runtime) override
        {
            if (!trove::get_player().has_value() || !trove::get_world().has_value())
                return;

            std::optional<entity> entity_found = trove::get_world()->get_closest_entity<5.0f>(
                trove::get_player()->get_position(), [](const entity& e) { return e.is_chest(); });

            if (entity_found.has_value() && entity_found->get_position())
            {
                *trove::get_player()->get_position() = *entity_found->get_position();
            }
        }
    };

} // namespace rooLick::components
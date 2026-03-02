#pragma once

#include "radar_component.hpp"

namespace rooLick::components
{
    class chest_radar final : public radar_component
    {
      protected:
        bool filter(const entity& e) override
        {
            return e.is_chest();
        }
    };

} // namespace rooLick::components
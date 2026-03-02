#pragma once

#include "radar_component.hpp"

namespace rooLick::components
{
    class boss_radar final : public radar_component
    {
      protected:
        bool filter(const entity& e) override
        {
            return e.is_boss();
        }
    };

} // namespace rooLick::components
#pragma once

#include "../trove.hpp"
#include "action_component.hpp"
#include <libhat.hpp>

namespace rooLick::components
{
    class superjump final : public action_component
    {
        void on_action() override
        {
            if (trove::get_player() && trove::get_player()->get_velocity())
            {
                trove::get_player()->get_velocity()->y = 33.0f;
            }
        }
    };
} // namespace rooLick::components
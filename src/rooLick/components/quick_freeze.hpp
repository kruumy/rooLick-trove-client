#pragma once

#include "../trove.hpp"
#include "action_component.hpp"
#include <libhat.hpp>

namespace rooLick::components
{
    class quick_freeze final : public action_component
    {
        void on_action() override
        {
            trove::get_player()->get_velocity()->x = 0.0f;
            trove::get_player()->get_velocity()->y = 0.0f;
            trove::get_player()->get_velocity()->z = 0.0f;
        }
    };
} // namespace rooLick::components
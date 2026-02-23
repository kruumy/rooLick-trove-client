#pragma once

#include "component.hpp"
#include <libhat.hpp>

namespace rooLick::components
{
    class action_component : public component
    {
      protected:
        virtual void on_action() = 0;

      private:
        bool on_enable() override
        {
            on_action();
            this->disable();
            return true;
        }
        bool on_disable() override
        {
            return true;
        }
    };
} // namespace rooLick::components
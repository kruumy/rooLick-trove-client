#pragma once

#include <imgui.h>
#include <reshade.hpp>
#include <unordered_map>

namespace rooLick::components
{
    class component
    {
      public:
        void enable()
        {
            if (!enabled && on_enable())
                enabled = true;
        }
        void disable()
        {
            if (enabled && on_disable())
                enabled = false;
        }
        void toggle()
        {
            enabled ? disable() : enable();
        }
        [[nodiscard]] inline bool get_enabled() const
        {
            return enabled;
        }
        void render(reshade::api::effect_runtime* runtime)
        {
            if (enabled)
                on_render(runtime);
        }

        struct binding
        {
            enum
            {
                TOGGLE,
                HOLD,
                INVERT_HOLD
            } event_type = TOGGLE;
            enum
            {
                KEYBOARD,
                XINPUT
            } btn_type = KEYBOARD;
            const component* dependent_component = nullptr;
            bool prev = false;
        };
        std::unordered_map<int, binding> binds;

      protected:
        virtual bool on_enable()
        {
            return true;
        }
        virtual bool on_disable()
        {
            return true;
        }
        virtual void on_render(reshade::api::effect_runtime* runtime)
        {
        }
        virtual void on_lazy_init()
        {
            // TODO
        }

      private:
        bool enabled = false;
    };

} // namespace rooLick::components
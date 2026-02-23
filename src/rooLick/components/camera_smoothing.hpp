#pragma once

#include "safetyhook.hpp"
#include "safetyhook/mid_hook.hpp"
#include "sigscan_component.hpp"

namespace rooLick::components
{
    class camera_smoothing : public sigscan_component<"0F C6 C9 00 0F 59 CF 0F C6 C0 00 0F 59 C8", 0x0>
    {
        std::optional<safetyhook::MidHook> hook;

        static void destination(SafetyHookContext& ctx)
        {
            static float camera_smoothing_override = 0.2f;
            ctx.xmm0.f32[0] = camera_smoothing_override;
        }

        bool on_enable() override
        {
            if (!hook.has_value() && this->get_sigscan_result())
            {
                auto temp_hook = safetyhook::MidHook::create(this->get_sigscan_result(), destination,
                                                             safetyhook::MidHook::Flags::StartDisabled);
                if (!temp_hook.has_value())
                    return false;
                hook = std::move(temp_hook.value());
            }

            return hook.has_value() ? hook->enable().has_value() : false;
        }

        bool on_disable() override
        {
            return hook.has_value() ? hook->disable().has_value() : false;
        }
    };
} // namespace rooLick::components
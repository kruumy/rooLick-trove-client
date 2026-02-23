#pragma once

#include "../entity.hpp"
#include "../trove.hpp"
#include "safetyhook.hpp"
#include "safetyhook/mid_hook.hpp"
#include "sigscan_component.hpp"
#include <optional>

namespace rooLick::components
{
    class movement_speed
        : public sigscan_component<
              "D8 0D ?? ?? ?? ?? D9 5D FC 74 ?? F3 0F 10 86 ?? ?? ?? ?? F3 0F 59 45 FC F3 0F 11 45 FC", 0x9>
    {
        std::optional<safetyhook::MidHook> hook;

        static void destination(SafetyHookContext& ctx)
        {
            static float movement_speed_override = 50.0f;
            entity ent(ctx.esi);
            if (ent.get_position() && trove::get_player() && trove::get_player()->get_position())
            {
                if (*ent.get_position() == *trove::get_player()->get_position())
                    std::memcpy(reinterpret_cast<void*>(ctx.ebp - 4), &movement_speed_override, sizeof(float));
            }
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
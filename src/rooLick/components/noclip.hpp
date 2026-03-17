#pragma once

#include "../trove.hpp"
#include "safetyhook.hpp"
#include "safetyhook/mid_hook.hpp"
#include "sigscan_component.hpp"
#include <cstdint>
#include <optional>
#include <utility>

namespace rooLick::components
{
    class noclip : public sigscan_component<"FF 50 14 8B 53 18", 0x3>
    {
        std::optional<safetyhook::MidHook> hook;
        inline static uintptr_t eip_address = 0x0;

        static void destination(SafetyHookContext& ctx)
        {
            if (eip_address && trove::get_player() && trove::get_player()->get_position())
            {
                if (glm::distance(glm::vec3(ctx.xmm5.f32[0], ctx.xmm5.f32[1], ctx.xmm5.f32[2]),
                                  *trove::get_player()->get_position()) <=
                    3.0f) // TODO find better way to detect player, this doesnt work on low fps i think.
                          // one possible solution might be to save some indentifier of this interation in the hook so
                          // we dont need to check position distances for each hitbox

                {
                    ctx.eip = eip_address;
                }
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

                hat::scan_result eip_address_scan =
                    hat::find_pattern(hat::compile_signature<"0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0">(), ".text",
                                      hat::process::get_process_module());
                if (eip_address_scan.has_result())
                {
                    eip_address = reinterpret_cast<uintptr_t>(eip_address_scan.get());
                }
            }

            return hook.has_value() ? hook->enable().has_value() : false;
        }

        bool on_disable() override
        {
            return hook.has_value() ? hook->disable().has_value() : false;
        }
    };
} // namespace rooLick::components
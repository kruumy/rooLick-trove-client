#pragma once
#include "entity.hpp"
#include "patch.hpp"
#include "player.hpp"
#include "world.hpp"
#include <libhat.hpp>
#include <optional>
#include <safetyhook.hpp>

namespace rooLick::trove
{
    template <hat::fixed_string signature>
    inline void make_patch(const std::initializer_list<uint8_t> bytes, std::optional<patch>& cache, int offset = 0x0)
    {
        hat::scan_result result =
            hat::find_pattern(hat::compile_signature<signature>(), ".text", hat::process::get_process_module());
        if (result.has_result())
        {
            cache.emplace(reinterpret_cast<uintptr_t>(result.get()) + offset, bytes);
        }
    }

    inline std::optional<patch>& get_noclip()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0">({0x0F, 0x87}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_bypass()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"DC 67 68 C6">({0xDC, 0x47}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_jump_speed()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"0F 28 05 ?? ?? ?? ?? ?? 29 40 40">({0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_noclip_camera()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"0F 29 01 C7 41 34 00 00 00 00 0F">({0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_infinite_flight()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"D8 0D ?? ?? ?? ?? D9 EE D9 C9 DB F1 DD D9">({0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_anti_knockback()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"0F 58 08 0F 2E">({0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_fast_water()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch<"B9 02 00 00 00 ?? ?? ?? 3B B7">({0x90, 0x90, 0x90}, cached, 5);
        }
        return cached;
    }

    // TODO cleanup

    inline float camera_smoothing_override = 0.2f; // 0.9f is default
    inline std::optional<safetyhook::MidHook>& get_camera_smoothing_hook()
    {
        static std::optional<safetyhook::MidHook> cached;

        if (!cached.has_value())
        {
            hat::scan_result scan_result =
                hat::find_pattern(hat::compile_signature<"0F C6 C9 00 0F 59 CF 0F C6 C0 00 0F 59 C8">(), ".text",
                                  hat::process::get_process_module());
            if (scan_result.has_result())
            {
                auto hook = safetyhook::MidHook::create(
                    reinterpret_cast<void*>(scan_result.get()),
                    [](SafetyHookContext& ctx) { ctx.xmm0.f32[0] = camera_smoothing_override; },
                    safetyhook::MidHook::Flags::StartDisabled);
                if (hook.has_value())
                {
                    cached.emplace(std::move(hook.value()));
                }
            }
        }

        return cached;
    }

    inline std::optional<player>& get_player()
    {
        static std::optional<player> cached;

        if (!cached.has_value())
        {
            hat::scan_result result = hat::find_pattern(
                hat::compile_signature<"55 8B EC 83 E4 F8 83 EC 08 F3 0F 2A 45 10 56 8B F1 57 8B 3D">(), ".text",
                hat::process::get_process_module());
            if (result.has_result())
            {
                uintptr_t player_addr = utils::get_address<0x0>(reinterpret_cast<uintptr_t>(result.get()) + 0x14);
                if (player_addr)
                {
                    cached.emplace(player_addr);
                }
            }
        }

        return cached;
    }

    inline std::optional<world>& get_world()
    {
        static std::optional<world> cached;
        if (!cached.has_value())
        {
            hat::scan_result result = hat::find_pattern(
                hat::compile_signature<
                    "55 8B EC 83 7D 08 04 75 10 A1 ?? ?? ?? ?? 85 C0 74 07 C6 80 59 01 00 00 01 5D C2 04 00">(),
                ".text", hat::process::get_process_module());

            if (result.has_result())
            {
                uintptr_t offseted_result = reinterpret_cast<uintptr_t>(result.get()) + 0x0A;
                uintptr_t world_addr = utils::get_address<0x0>(offseted_result);
                if (world_addr)
                {
                    cached.emplace(world_addr);
                }
            }
        }
        return cached;
    }
    inline std::optional<safetyhook::MidHook>& get_player_noclip()
    {
        static std::optional<safetyhook::MidHook> cached;

        if (!cached.has_value())
        {
            // backup if below breaks noclip {75 38 8B 43 08} xmm5 is pos
            hat::scan_result hook_address_unoffsetted_scan = hat::find_pattern(
                hat::compile_signature<"FF 50 14 8B 53 18">(), ".text", hat::process::get_process_module());
            hat::scan_result eip_address_scan = hat::find_pattern(
                hat::compile_signature<"0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0">(), ".text",
                hat::process::get_process_module()); // ebp here might be entity? TODO better noclip player detection

            if (hook_address_unoffsetted_scan.has_result() && eip_address_scan.has_result())
            {
                uintptr_t hook_address = reinterpret_cast<uintptr_t>(hook_address_unoffsetted_scan.get()) + 0x3;
                static uintptr_t eip_address = reinterpret_cast<uintptr_t>(eip_address_scan.get());
                auto hook = safetyhook::MidHook::create(
                    hook_address,
                    [](SafetyHookContext& ctx) {
                        auto player = trove::get_player();
                        if (player && player->get_position())
                        {
                            if (glm::distance(glm::vec3(ctx.xmm5.f32[0], ctx.xmm5.f32[1], ctx.xmm5.f32[2]),
                                              *player->get_position()) <= 3.0f)
                            {
                                ctx.eip = eip_address;
                            }
                        }
                    },
                    safetyhook::MidHook::Flags::StartDisabled);
                if (hook.has_value())
                {
                    cached.emplace(std::move(hook.value()));
                }
            }
        }

        return cached;
    }

    inline float movement_speed_override = 50.0f;
    inline std::optional<safetyhook::MidHook>& get_movement_speed_hook()
    {
        static std::optional<safetyhook::MidHook> cached;

        if (!cached.has_value())
        {
            hat::scan_result result = hat::find_pattern(
                hat::compile_signature<
                    "D8 0D ?? ?? ?? ?? D9 5D FC 74 ?? F3 0F 10 86 ?? ?? ?? ?? F3 0F 59 45 FC F3 0F 11 45 FC">(),
                ".text", hat::process::get_process_module());
            if (result.has_result())
            {
                uintptr_t offseted_result = reinterpret_cast<uintptr_t>(result.get()) + 0x9;
                auto hook = safetyhook::MidHook::create(
                    reinterpret_cast<void*>(offseted_result),
                    [](SafetyHookContext& ctx) {
                        entity ent(ctx.esi);
                        if (ent.get_position() && trove::get_player() && trove::get_player()->get_position())
                        {
                            if (*ent.get_position() == *trove::get_player()->get_position())
                                std::memcpy(reinterpret_cast<void*>(ctx.ebp - 4), &movement_speed_override,
                                            sizeof(float));
                        }
                    },
                    safetyhook::MidHook::Flags::StartDisabled);
                if (hook.has_value())
                {
                    cached.emplace(std::move(hook.value()));
                }
            }
        }

        return cached;
    }

    // PlayEntitySpawnSound?         55 8B EC 83 E4 F0 81 EC ? ? ? ? 56 57 8B F9 8B 4F 58 8B 01
    // ^returning early here makes a lot of audio not play mainly enemy death

} // namespace rooLick::trove
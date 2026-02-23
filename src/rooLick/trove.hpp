#pragma once
#include "player.hpp"
#include "world.hpp"
#include <libhat.hpp>
#include <optional>
#include <safetyhook.hpp>

namespace rooLick::trove
{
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

    // PlayEntitySpawnSound?         55 8B EC 83 E4 F0 81 EC ? ? ? ? 56 57 8B F9 8B 4F 58 8B 01
    // ^returning early here makes a lot of audio not play mainly enemy death

} // namespace rooLick::trove
#pragma once

#include "patch_component.hpp"

namespace rooLick::components::patches
{
    class bypass final : public patch_component<"DC 67 68 C6", 0, 0xDC, 0x47>
    {
    };
    class jump_speed final
        : public patch_component<"0F 28 05 ?? ?? ?? ?? ?? 29 40 40", 0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90>
    {
    };
    class noclip_camera final : public patch_component<"0F 29 01 C7 41 34 00 00 00 00 0F", 0, 0x90, 0x90, 0x90>
    {
    };
    class infinite_flight final
        : public patch_component<"D8 0D ?? ?? ?? ?? D9 EE D9 C9 DB F1 DD D9", 0, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90>
    {
    };
    class anti_knockback final : public patch_component<"0F 58 08 0F 2E", 0, 0x90, 0x90, 0x90>
    {
    };
    class fast_water final : public patch_component<"B9 02 00 00 00 ?? ?? ?? 3B B7", 5, 0x90, 0x90, 0x90>
    {
    };
} // namespace rooLick::components::patches
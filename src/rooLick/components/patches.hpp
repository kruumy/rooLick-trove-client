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
        // EAX and XMM5 might be entity position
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
    class anti_afk final
        : public patch_component<"55 8B EC 83 E4 F8 D9 EE 83 EC 58", 0, 0xC3> // TODO double check this works
    {
    };
    class auto_attack final : public patch_component<"DF F1 DD D8 72 1F", 0, 0xDF, 0xD0>
    {
    };
    class extended_map final
        : public patch_component<
              "77 ?? B8 ?? ?? ?? ?? F3 0F 10 08 F3 0F 11 89 ?? ?? ?? ?? 8B 89 D0 00 00 00 85 C9 74 ??", 0, 0xEB>
    {
    };
} // namespace rooLick::components::patches
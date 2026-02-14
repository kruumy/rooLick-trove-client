#pragma once
#include "boolean_memcpy.hpp"
#include <cstdint>
#include <libmem/libmem.hpp>
#include <optional>

namespace rooLick::trove
{
    inline uintptr_t sig_scan_main_module(const char* sig)
    {
        std::optional<libmem::Module> main_module = libmem::FindModule(libmem::GetProcess()->name.c_str());
        if (!main_module)
        {
            return 0;
        }
        return libmem::SigScan(sig, main_module->base, main_module->size).value_or(0);
    }

    inline boolean_memcpy<2> noclip(
        []() -> uintptr_t { return sig_scan_main_module("0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0"); }, {0x0F, 0x87});

    inline boolean_memcpy<2> noclip_correction_bypass([]() -> uintptr_t { return sig_scan_main_module("DC 67 68 C6"); },
                                                      {0xDC, 0x47});

    inline boolean_memcpy<7> jump_speed(
        []() -> uintptr_t { return sig_scan_main_module("0F 28 05 ?? ?? ?? ?? ?? 29 40 40"); },
        {0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90});

    inline boolean_memcpy<3> noclip_camera(
        []() -> uintptr_t { return sig_scan_main_module("0F 29 01 C7 41 34 00 00 00 00 0F"); }, {0x90, 0x90, 0x90});

    inline boolean_memcpy<6> glider_never_down(
        []() -> uintptr_t { return sig_scan_main_module("D8 0D ?? ?? ?? ?? D9 EE D9 C9 DB F1 DD D9"); },
        {0x90, 0x90, 0x90, 0x90, 0x90, 0x90});

    inline boolean_memcpy<3> anti_knockback([]() -> uintptr_t { return sig_scan_main_module("0F 58 08 0F 2E"); },
                                            {0x90, 0x90, 0x90});

} // namespace rooLick::trove
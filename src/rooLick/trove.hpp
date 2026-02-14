#pragma once
#include "patch.hpp"
#include <libloaderapi.h>
#include <libmem/libmem.hpp>
#include <optional>

namespace rooLick::trove
{
    inline void make_patch(const char* signature, const std::initializer_list<uint8_t> bytes,
                           std::optional<patch>& cache)
    {
        if (auto module = libmem::FindModule(libmem::GetProcess()->name.c_str()))
        {
            if (auto scan = libmem::SigScan(signature, module->base, module->size))
            {
                cache.emplace(*scan, bytes);
            }
        }
    }

    inline std::optional<patch>& get_noclip()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0", {0x0F, 0x87}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_bypass()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("DC 67 68 C6", {0xDC, 0x47}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_jump_speed()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("0F 28 05 ?? ?? ?? ?? ?? 29 40 40", {0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_noclip_camera()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("0F 29 01 C7 41 34 00 00 00 00 0F", {0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_infinite_flight()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("D8 0D ?? ?? ?? ?? D9 EE D9 C9 DB F1 DD D9", {0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }

    inline std::optional<patch>& get_anti_knockback()
    {
        static std::optional<patch> cached;
        if (!cached.has_value())
        {
            make_patch("0F 58 08 0F 2E", {0x90, 0x90, 0x90}, cached);
        }
        return cached;
    }
} // namespace rooLick::trove
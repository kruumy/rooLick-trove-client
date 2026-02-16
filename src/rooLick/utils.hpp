#pragma once
#include "libhat/process.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace rooLick::utils
{
    inline uintptr_t get_address(uintptr_t addr, const std::vector<uintptr_t>& offsets)
    {
        if (!addr)
            return 0x0;
        for (const auto& offset : offsets)
        {
            if (addr == 0)
                return 0x0;

            std::span<const std::byte> region(reinterpret_cast<const std::byte*>(addr), sizeof(uintptr_t));
            if (!hat::process::is_readable(region)) // TODO test how slow this is
                return 0x0;

            uintptr_t pointed_to = *reinterpret_cast<const uintptr_t*>(addr);

            if (pointed_to == 0)
                return 0x0;
            addr = pointed_to + offset;
        }
        return addr;
    }
} // namespace rooLick::utils

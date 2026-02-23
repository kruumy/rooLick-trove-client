#pragma once

#include "sigscan_component.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <span>
#include <vector>

namespace rooLick::components
{
    template <hat::fixed_string signature, uintptr_t offset, std::uint8_t... patch_bytes>
    class patch_component : public sigscan_component<signature, offset>
    {
        bool on_enable() override
        {
            const auto address = this->get_sigscan_result();

            constexpr std::array<std::uint8_t, sizeof...(patch_bytes)> patch_data{patch_bytes...};

            if (original_bytes.empty())
            {
                original_bytes.resize(patch_data.size());
                std::memcpy(original_bytes.data(), reinterpret_cast<void*>(address), patch_data.size());
            }

            return write_to_protected(address, patch_data);
        }

        bool on_disable() override
        {
            if (original_bytes.empty())
                return false;

            return write_to_protected(this->get_sigscan_result(), std::span<const std::uint8_t>{original_bytes});
        }
        std::vector<std::uint8_t> original_bytes; // TODO make constexpr std::array

        static bool write_to_protected(uintptr_t address, std::span<const std::uint8_t> bytes)
        {
            hat::memory_protector prot(address, bytes.size(),
                                       hat::protection::Execute | hat::protection::Read | hat::protection::Write);

            std::memcpy(reinterpret_cast<void*>(address), bytes.data(), bytes.size());

            return true;
        }
    };
} // namespace rooLick::components
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <libmem/libmem.hpp>

namespace rooLick
{
    template <std::size_t N> class boolean_memcpy
    {
      public:
        explicit boolean_memcpy(uintptr_t (*address_getter)(), const std::array<std::uint8_t, N>& enabled_bytes,
                                const std::array<std::uint8_t, N>& disabled_bytes)
            : address_getter(address_getter), enabled_bytes(enabled_bytes), disabled_bytes(disabled_bytes)
        {
        }

        bool set_value(bool v)
        {
            uintptr_t addr = get_address();
            if (!addr)
            {
                return false;
            }
            std::array<uint8_t, N> bytes_to_write = v ? enabled_bytes : disabled_bytes;

            auto old_protection = libmem::ProtMemory(addr, bytes_to_write.size(), libmem::Prot::XRW);
            if (!old_protection)
            {
                return false;
            }
            if (libmem::WriteMemory(addr, bytes_to_write.data(), bytes_to_write.size()) < bytes_to_write.size())
            {
                return false;
            }
            libmem::ProtMemory(addr, bytes_to_write.size(), old_protection.value());

            return true;
        }

        bool get_value() const
        {
            // TODO, make safe
            uintptr_t addr = get_address();
            std::array<std::uint8_t, N> buffer{};

            auto old_protection = libmem::ProtMemory(addr, buffer.size(), libmem::Prot::XRW);
            libmem::ReadMemory(addr, buffer.data(), buffer.size());
            libmem::ProtMemory(addr, buffer.size(), old_protection.value());

            return buffer == enabled_bytes;
        }

        uintptr_t get_address() const
        {
            return address_getter();
        }

      private:
        uintptr_t (*address_getter)();
        const std::array<std::uint8_t, N> enabled_bytes;
        const std::array<std::uint8_t, N> disabled_bytes;
    };
} // namespace rooLick

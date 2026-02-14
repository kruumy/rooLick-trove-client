#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <libmem/libmem.hpp>
#include <optional>

namespace rooLick
{
    template <std::size_t N> class boolean_memcpy
    {
      public:
        explicit boolean_memcpy(uintptr_t (*address_getter)(), const std::array<std::uint8_t, N>& enabled_bytes)
            : address_getter(address_getter), enabled_bytes(enabled_bytes)
        {
        }

        bool set_value(bool v)
        {
            uintptr_t addr = get_address();
            if (!addr)
            {
                return false;
            }

            if (!disabled_bytes.has_value() && !init_disabled_bytes())
            {
                return false;
            }

            std::array<uint8_t, N> bytes_to_write = v ? enabled_bytes : disabled_bytes.value();

            std::optional<libmem::Prot> old_protection =
                libmem::ProtMemory(addr, bytes_to_write.size(), libmem::Prot::XRW);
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

        std::optional<bool> get_value() const
        {
            uintptr_t addr = get_address();
            if (!addr)
            {
                return std::nullopt;
            }
            std::array<std::uint8_t, N> buffer{};
            std::optional<libmem::Prot> old_protection = libmem::ProtMemory(addr, buffer.size(), libmem::Prot::XRW);
            if (!old_protection)
            {
                return std::nullopt;
            }
            if (libmem::ReadMemory(addr, buffer.data(), buffer.size()) < buffer.size())
            {
                return std::nullopt;
            }
            libmem::ProtMemory(addr, buffer.size(), old_protection.value());

            return buffer == enabled_bytes;
        }

        uintptr_t get_address()
        {
            if (!cached_address)
            {
                cached_address = address_getter();
            }
            return cached_address;
        }

      private:
        uintptr_t cached_address = 0x0;
        uintptr_t (*address_getter)();
        const std::array<std::uint8_t, N> enabled_bytes;
        std::optional<std::array<std::uint8_t, N>> disabled_bytes;

        bool init_disabled_bytes()
        {
            std::array<std::uint8_t, N> buffer{};

            std::optional<libmem::Prot> old_protection =
                libmem::ProtMemory(get_address(), buffer.size(), libmem::Prot::XRW);
            if (!old_protection)
                return false;

            if (libmem::ReadMemory(get_address(), buffer.data(), buffer.size()) < buffer.size())
                return false;

            libmem::ProtMemory(get_address(), buffer.size(), old_protection.value());

            disabled_bytes.emplace(buffer);
            return true;
        }
    };
} // namespace rooLick

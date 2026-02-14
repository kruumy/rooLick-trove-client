#pragma once
#include "libmem/libmem.hpp"
#include <Windows.h>
#include <cstdint>
#include <optional>
#include <vector>

namespace rooLick
{
    class patch
    {
      public:
        explicit patch(libmem::Address address, const std::initializer_list<uint8_t> bytes)
            : address(address), patch_bytes(bytes)
        {
        }

        ~patch()
        {
            disable();
        }

        bool enable()
        {
            if (original_bytes.empty())
            {
                original_bytes.resize(patch_bytes.size());
                if (!libmem::ReadMemory(address, original_bytes.data(), original_bytes.size()))
                {
                    return false;
                }
            }

            return write_to_protected(address, patch_bytes);
        }

        bool disable()
        {
            if (original_bytes.empty())
            {
                return false;
            }
            return write_to_protected(address, original_bytes);
        }

        inline bool set_state(bool state)
        {
            return state ? enable() : disable();
        }

      private:
        libmem::Address address = 0x0;
        std::vector<uint8_t> patch_bytes;
        std::vector<uint8_t> original_bytes;

        static bool write_to_protected(uintptr_t address, std::vector<uint8_t>& bytes)
        {
            auto oldProtection = libmem::ProtMemory(address, bytes.size(), libmem::Prot::XRW);
            if (!oldProtection)
            {
                return false;
            }

            if (!libmem::WriteMemory(address, bytes.data(), bytes.size()))
            {
                return false;
            }
            FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<LPCVOID>(address), bytes.size());
            libmem::ProtMemory(address, bytes.size(), oldProtection.value());

            return true;
        }
    };
} // namespace rooLick

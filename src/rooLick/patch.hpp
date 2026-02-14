#pragma once
#include "libhat/memory.hpp"
#include "libhat/memory_protector.hpp"
#include <Windows.h>
#include <cstdint>
#include <cstring>
#include <libhat.hpp>
#include <vector>

namespace rooLick
{
    class patch
    {
      public:
        explicit patch(uintptr_t address, const std::initializer_list<uint8_t> bytes)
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
                memcpy(original_bytes.data(), reinterpret_cast<void*>(address), original_bytes.size());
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

        inline bool get_state() const
        {
            if (original_bytes.empty())
                return false;
            return std::memcmp(reinterpret_cast<const void*>(address), patch_bytes.data(), patch_bytes.size()) == 0;
        }

        inline bool set_state(bool state)
        {
            return state ? enable() : disable();
        }

        inline bool toggle()
        {
            return set_state(!get_state());
        }

      private:
        uintptr_t address = 0x0;
        std::vector<uint8_t> patch_bytes;
        std::vector<uint8_t> original_bytes;

        static bool write_to_protected(uintptr_t address, std::vector<uint8_t>& bytes)
        {
            hat::memory_protector prot(address, bytes.size(),
                                       hat::protection::Execute | hat::protection::Read | hat::protection::Write);
            if (!memcpy(reinterpret_cast<void*>(address), bytes.data(), bytes.size()))
            {
                return false;
            }
            return true;
        }
    };
} // namespace rooLick

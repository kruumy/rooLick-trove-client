#pragma once

#include "libmem/libmem.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <rpcndr.h>
#include <vector>
namespace rooLick
{
    class patch
    {
      public:
        static std::optional<DWORD> protect(libmem::Address address, size_t size, DWORD protection);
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
        }

        bool disable()
        {
        }

        bool set_state(bool state)
        {
        }

      private:
        libmem::Address address = 0x0;
        const std::vector<uint8_t> patch_bytes;
        std::vector<uint8_t> original_bytes;
    };
} // namespace rooLick

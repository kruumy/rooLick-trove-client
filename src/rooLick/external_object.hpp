#pragma once
#include <cstdint>

namespace rooLick
{
    class external_object
    {
      public:
        uintptr_t address;
        explicit external_object(uintptr_t address) : address(address)
        {
        }
    };
} // namespace rooLick
#pragma once
#include <Windows.h>
#include <cstdint>
#include <initializer_list>
#include <vector>

namespace rooLick
{
    template <typename T> class deep_pointer
    {
      public:
        deep_pointer(uintptr_t base, std::initializer_list<uintptr_t> offsets) : base(base), offsets(offsets)
        {
        }

        static T* get_address(uintptr_t addr, const std::vector<uintptr_t>& offsets)
        {
            if (!addr)
                return nullptr;
            for (const auto& offset : offsets)
            {
                if (addr == 0)
                    return nullptr;
                uintptr_t pointed_to = *reinterpret_cast<uintptr_t*>(addr);
                if (pointed_to == 0)
                    return nullptr;
                addr = pointed_to + offset;
            }
            return reinterpret_cast<T*>(addr);
        }

        T* operator->()
        {
            return get_address(base, offsets);
        }

        operator bool() const
        {
            return get_address(base, offsets) != nullptr;
        }

        bool operator==(const T* other)
        {
            return get_address(base, offsets) == other;
        }

        bool operator!=(const T* other)
        {
            return get_address(base, offsets) != other;
        }
        T* get() const
        {
            return get_address(base, offsets);
        }

      private:
        uintptr_t base;
        std::vector<uintptr_t> offsets;
    };
} // namespace rooLick

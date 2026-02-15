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

        static T* get_address(void* base, const std::vector<uintptr_t>& offsets)
        {
            if (offsets.empty())
                return static_cast<T*>(base);

            uint8_t* address = static_cast<uint8_t*>(base);
            for (size_t i = 0; i < offsets.size(); ++i)
            {
                address = *reinterpret_cast<uint8_t**>(address);
                if (!address)
                    return nullptr;
                address += offsets[i];
            }
            return reinterpret_cast<T*>(address);
        }

        T* operator->()
        {
            return get_address(reinterpret_cast<void*>(base), offsets);
        }

        operator bool() const
        {
            return get_address(reinterpret_cast<void*>(base), offsets) != nullptr;
        }

        bool operator==(const T* other)
        {
            return get_address(reinterpret_cast<void*>(base), offsets) == other;
        }

        bool operator!=(const T* other)
        {
            return get_address(reinterpret_cast<void*>(base), offsets) != other;
        }
        T* get() const
        {
            return get_address(reinterpret_cast<void*>(base), offsets);
        }

      private:
        uintptr_t base;
        std::vector<uintptr_t> offsets;
    };
} // namespace rooLick

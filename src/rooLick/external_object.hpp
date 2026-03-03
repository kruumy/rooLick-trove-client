#pragma once
#include "utils.hpp"
#include <cstdint>
#include <unordered_map>

namespace rooLick
{
    class external_object
    {
      public:
        uintptr_t address;

        explicit external_object(uintptr_t address) : address(address)
        {
        }

      private:
        mutable std::unordered_map<size_t, uintptr_t> m_cache;
        template <uintptr_t first_offset, uintptr_t... offsets> static constexpr size_t make_key()
        {
            size_t key = first_offset;
            ((key = key + offsets), ...);
            return key;
        }

      protected:
        template <class T, uintptr_t first_offset, uintptr_t... offsets> T get_address_cached() const
        {
            // TODO rework
            constexpr size_t key = make_key<first_offset, offsets...>();

            auto it = m_cache.find(key);
            if (it != m_cache.end())
                return reinterpret_cast<T>(it->second);

            uintptr_t final_addr = utils::get_address<offsets...>(address + first_offset);
            m_cache[key] = final_addr;

            return reinterpret_cast<T>(final_addr);
        }
    };
} // namespace rooLick
#pragma once
#include "external_object.hpp"
#include "utils.hpp"
#include <cstdint>
#include <glm/vec3.hpp>
#include <string_view>

namespace rooLick
{
    class entity : public external_object
    {
      public:
        explicit entity(uintptr_t address) : external_object(address)
        {
        }

        inline glm::vec3* get_position() const
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address<0xC4, 0x4, 0x80>(address + 0x58));
        }
        inline const char* get_name() const
        {
            return reinterpret_cast<const char*>(utils::get_address<0x64, 0x0>(address + 0x58));
        }
        inline uint32_t* get_level() const
        {
            return reinterpret_cast<uint32_t*>(utils::get_address<0xC4, 0x54, 0x120>(address + 0x58));
        }
        inline double* get_health() const
        {
            return reinterpret_cast<double*>(utils::get_address<0xC4, 0x84, 0x80>(address + 0x58));
        }

        inline bool is_chest() const
        {
            const char* name = get_name();
            if (!name)
                return false;
            const std::string_view name_view = std::string_view(name);
            return name_view.starts_with("gameplay/chest_quest") && !name_view.contains("rune");
        }
        inline bool is_skull() const
        {
            const char* name = get_name();
            return name && std::string_view(name).starts_with("quest_assault_trigger");
        }
    };
} // namespace rooLick
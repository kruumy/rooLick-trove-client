#pragma once
#include "external_object.hpp"
#include "glm/ext/vector_float3.hpp"
#include "utils.hpp"
#include <glm/vec3.hpp>

namespace rooLick
{
    class entity : public external_object
    {
      public:
        explicit entity(uintptr_t address) : external_object(address)
        {
        }
        inline glm::vec3* get_position()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address(address, {0x58, 0xC4, 0x4, 0x80}));
        }
        inline const char* get_name()
        {
            return reinterpret_cast<const char*>(utils::get_address(address, {0x58, 0x64, 0x0}));
        }
        inline uint32_t get_level()
        {
            return utils::get_address(address, {0x58, 0xC4, 0x54, 0x120});
        }
        // deep_pointer<bool> is_dead{address, {0x58, 0x0}};
        // deep_pointer<double> health{address, {0x58, 0xC4, 0x84, 0x80}};
    };
} // namespace rooLick
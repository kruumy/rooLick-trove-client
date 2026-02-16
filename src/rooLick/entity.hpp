#pragma once

#include "deep_pointer.hpp"
#include "external_object.hpp"
#include <glm/vec3.hpp>

namespace rooLick
{
    class entity : public external_object
    {
      public:
        explicit entity(uintptr_t address) : external_object(address)
        {
        }
        deep_pointer<glm::vec3> position{address, {0x58, 0xC4, 0x4, 0x80}};
        deep_pointer<int> level{address, {0x58, 0xC4, 0x54, 0x120}};
        deep_pointer<char> name{address, {0x58, 0x64, 0x0}};
        deep_pointer<bool> is_dead{address, {0x58, 0x0}};
        deep_pointer<double> health{address, {0x58, 0xC4, 0x84, 0x80}};
    };
} // namespace rooLick
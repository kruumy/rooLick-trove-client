#pragma once
#include "deep_pointer.hpp"
#include "external_object.hpp"
#include <cstdint>
#include <glm/vec3.hpp>

namespace rooLick
{
    class world : public external_object
    {
      public:
        explicit world(uintptr_t address) : external_object(address)
        {
        }

        deep_pointer<glm::vec3> position{address, {0x0, 0x28, 0xC4, 0x4, 0x80}};
        deep_pointer<glm::vec3> velocity{address, {0x0, 0x28, 0xC4, 0x4, 0xB0}};
    };
} // namespace rooLick
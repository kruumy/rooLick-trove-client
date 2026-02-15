#pragma once

#include "deep_pointer.hpp"
#include "external_object.hpp"
#include <glm/vec3.hpp>

namespace rooLick
{
    class player : public external_object
    {
      public:
        explicit player(uintptr_t address) : external_object(address)
        {
        }

        deep_pointer<glm::vec3> position{address, {0x0, 0x28, 0xC4, 0x4, 0x80}};
        deep_pointer<glm::vec3> velocity{address, {0x0, 0x28, 0xC4, 0x4, 0xB0}};

        deep_pointer<char> name{address, {0x0, 0x28, 0x1D0, 0x0}};
        deep_pointer<double> health{address, {0x0, 0x28, 0x1A4, 0x80}};

        deep_pointer<glm::vec3> camera_position{address, {0x4, 0x24, 0x84, 0x0, 0x100}};
        deep_pointer<float> camera_v{address, {0x4, 0x2C}};
        deep_pointer<float> camera_h{address, {0x4, 0x28}};
    };
} // namespace rooLick
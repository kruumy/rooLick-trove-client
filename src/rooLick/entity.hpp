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
    };
} // namespace rooLick
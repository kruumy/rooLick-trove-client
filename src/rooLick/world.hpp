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
    };
} // namespace rooLick
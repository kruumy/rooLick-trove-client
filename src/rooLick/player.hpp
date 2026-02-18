#pragma once

#include "external_object.hpp"
#include "glm/fwd.hpp"
#include "utils.hpp"
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace rooLick
{
    class player : public external_object
    {
      public:
        explicit player(uintptr_t address) : external_object(address)
        {
        }

        inline glm::vec3* get_position()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address(address, {0x0, 0x28, 0xC4, 0x4, 0x80}));
        }
        inline glm::vec3* get_velocity()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address(address, {0x0, 0x28, 0xC4, 0x4, 0xB0}));
        }

        // 0.0 looking south
        // 3.14 looking north
        // right = -
        // left = +
        inline float* get_camera_v()
        {
            return reinterpret_cast<float*>(utils::get_address(address, {0x4, 0x2C}));
        }
        // -1.5 looking up
        // 1.5 looking down
        inline float* get_camera_h()
        {
            return reinterpret_cast<float*>(utils::get_address(address, {0x4, 0x28}));
        }

        inline glm::vec3* get_camera_position_offset()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address(address, {0x4, 0x24, 0x84, 0x0, 0x100}));
        }
        inline glm::mat4* get_view_matrix()
        {
            return reinterpret_cast<glm::mat4*>(utils::get_address(address, {0x20, 0x1F0}));
        }
        inline char* get_name()
        {
            return reinterpret_cast<char*>(utils::get_address(address, {0x0, 0x28, 0x1D0, 0x0}));
        }
        inline double* get_health()
        {
            return reinterpret_cast<double*>(utils::get_address(address, {0x0, 0x28, 0x1A4, 0x80}));
        }
        inline float* get_energy_percent()
        {
            return reinterpret_cast<float*>(utils::get_address(address, {0x0, 0x28, 0x1A4, 0xA0}));
        }
    };
} // namespace rooLick
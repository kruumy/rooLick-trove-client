#pragma once
#include "external_object.hpp"
#include "utils.hpp"
#include <glm/matrix.hpp>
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
            return reinterpret_cast<glm::vec3*>(utils::get_address<0x0, 0x28, 0xC4, 0x4, 0x80>(address));
        }
        inline glm::vec3* get_velocity()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address<0x0, 0x28, 0xC4, 0x4, 0xB0>(address));
        }

        // 0.0 looking south
        // 3.14 looking north
        // right = -
        // left = +
        inline float* get_camera_v()
        {
            return reinterpret_cast<float*>(utils::get_address<0x4, 0x2C>(address));
        }
        // -1.5 looking up
        // 1.5 looking down
        inline float* get_camera_h()
        {
            return reinterpret_cast<float*>(utils::get_address<0x4, 0x28>(address));
        }

        inline glm::vec3* get_camera_position_offset()
        {
            return reinterpret_cast<glm::vec3*>(utils::get_address<0x4, 0x24, 0x84, 0x0, 0x100>(address));
        }
        inline glm::mat4* get_view_matrix()
        {
            return reinterpret_cast<glm::mat4*>(utils::get_address<0x20, 0x1F0>(address));
        }
        inline char* get_name()
        {
            return reinterpret_cast<char*>(utils::get_address<0x0, 0x28, 0x1D0, 0x0>(address));
        }
        inline double* get_health()
        {
            return reinterpret_cast<double*>(utils::get_address<0x0, 0x28, 0x1A4, 0x80>(address));
        }
        inline float* get_energy_percent()
        {
            return reinterpret_cast<float*>(utils::get_address<0x0, 0x28, 0x1A4, 0xA0>(address));
        }
    };
} // namespace rooLick
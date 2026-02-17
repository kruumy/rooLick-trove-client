#pragma once
#include "libhat/process.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <glm/matrix.hpp>
#include <glm/vec2.hpp>
#include <span>
#include <vector>

namespace rooLick::utils
{
    inline uintptr_t get_address(uintptr_t addr, const std::vector<uintptr_t>& offsets)
    {
        if (!addr)
            return 0x0;
        for (const auto& offset : offsets)
        {
            if (addr == 0)
                return 0x0;

            std::span<const std::byte> region(reinterpret_cast<const std::byte*>(addr), sizeof(uintptr_t));
            if (!hat::process::is_readable(region)) // TODO test how slow this is
                return 0x0;

            uintptr_t pointed_to = *reinterpret_cast<const uintptr_t*>(addr);

            if (pointed_to == 0)
                return 0x0;
            addr = pointed_to + offset;
        }
        return addr;
    }

    inline glm::vec2 world_to_screen(const glm::vec3& worldPos, const glm::mat4& viewProj, int width, int height)
    {
        glm::vec4 clipSpace = viewProj * glm::vec4(worldPos, 1.0f);

        if (clipSpace.w <= 0.0f)
            return glm::vec2(-1.0f); // Behind camera

        glm::vec3 ndc = glm::vec3(clipSpace) / clipSpace.w;

        glm::vec2 screen;
        screen.x = (ndc.x + 1.0f) * 0.5f * width;
        screen.y = (1.0f - ndc.y) * 0.5f * height;

        return screen;
    }

} // namespace rooLick::utils

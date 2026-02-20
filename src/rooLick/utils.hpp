#pragma once
#include <Windows.h>
#include <cstdint>
#include <glm/matrix.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <libhat.hpp>
#include <winbase.h>

namespace rooLick::utils
{

    inline uintptr_t get_address(uintptr_t base, const std::vector<uintptr_t>& offsets)
    {
        // TODO test speed using caches virtual query instead
        uintptr_t addr = base;

        if (!addr)
            return 0;

        for (const auto& offset : offsets)
        {
            if (IsBadReadPtr(reinterpret_cast<void*>(addr), sizeof(uintptr_t)))
                return 0;

            uintptr_t pointed_to = *reinterpret_cast<uintptr_t*>(addr);

            if (!pointed_to)
                return 0;

            addr = pointed_to + offset;
        }
        if (IsBadReadPtr(reinterpret_cast<void*>(addr), sizeof(uintptr_t)))
            return 0;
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

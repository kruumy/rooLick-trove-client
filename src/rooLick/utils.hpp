#pragma once
#include <Windows.h>
#include <cstdint>
#include <glm/matrix.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <winbase.h>

namespace rooLick::utils
{
    inline uintptr_t get_address(uintptr_t addr, const std::vector<uintptr_t>& offsets)
    {
        if (!addr)
            return 0x0;
        for (const auto& offset : offsets)
        {
            if (!addr)
                return 0x0;

            if (IsBadReadPtr(reinterpret_cast<const std::byte*>(addr), sizeof(uintptr_t)))
                return 0x0;

            uintptr_t pointed_to = *reinterpret_cast<const uintptr_t*>(addr);

            if (!pointed_to)
                return 0x0;

            addr = pointed_to + offset;
        }
        return addr;
    }
    // TODO
    inline uintptr_t new_get_address(uintptr_t addr, const std::vector<uintptr_t>& offsets)
    {
        if (!addr || offsets.empty())
            return addr;

        for (size_t i = 0; i + 1 < offsets.size(); ++i)
        {
            uintptr_t* to_read = reinterpret_cast<uintptr_t*>(addr + offsets[i]);
            if (IsBadReadPtr(to_read, sizeof(to_read)))
                return 0;
            addr = *to_read;
        }

        return addr + offsets.back();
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

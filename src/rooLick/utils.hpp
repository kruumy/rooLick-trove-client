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
    inline uintptr_t safe_deref(uintptr_t addr)
    {
        if (!addr || IsBadReadPtr(reinterpret_cast<void*>(addr), sizeof(uintptr_t)))
            return 0;
        uintptr_t pointed_to = *reinterpret_cast<uintptr_t*>(addr);
        return pointed_to ? pointed_to : 0;
    }

    template <uintptr_t... offsets> inline uintptr_t get_address(uintptr_t base)
    {
        uintptr_t addr = base;
        (((addr = safe_deref(addr)) ? (addr += offsets) : 0), ...);

        if (!addr || IsBadReadPtr(reinterpret_cast<void*>(addr),
                                  sizeof(uintptr_t))) // TODO test using cached VirtualQuery instead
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

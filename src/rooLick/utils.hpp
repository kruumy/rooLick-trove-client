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
    inline constexpr bool looks_like_pointer(uintptr_t v)
    {
        constexpr uintptr_t LOW_PTR = 0x10000;
#if defined(_WIN64)
        constexpr uintptr_t HI_PTR = 0x00007FFFFFFFFFFF;
#else
        constexpr uintptr_t HI_PTR = 0x7FFFFFFF;
#endif
        return (v - LOW_PTR) <= (HI_PTR - LOW_PTR);
    }

    inline bool IsBadReadPtrFast(uintptr_t lp)
    {
        return !looks_like_pointer(lp) || IsBadReadPtr(reinterpret_cast<void*>(lp), sizeof(uintptr_t));
    }

    inline uintptr_t safe_deref(uintptr_t addr)
    {
        if (!addr || IsBadReadPtrFast(addr))
            return 0;
        uintptr_t pointed_to = *reinterpret_cast<uintptr_t*>(addr);
        return pointed_to ? pointed_to : 0;
    }

    template <uintptr_t... offsets> inline uintptr_t get_address(uintptr_t base)
    {
        uintptr_t addr = base;
        (((addr = safe_deref(addr)) ? (addr += offsets) : 0), ...);

        if (!addr || IsBadReadPtrFast(addr))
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

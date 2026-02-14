#pragma once
#include "utility/Scan.hpp"
#include <cstddef>
#include <libloaderapi.h>
#include <utility/Module.hpp>
#include <utility/Patch.hpp>
#include <utility/Pattern.hpp>

namespace rooLick::trove
{
    // TODO handle scans failing
    inline Patch noclip(
        utility::scan(utility::get_executable(), "0F ? F0 05 00 00 0F 28 45 E0 0F 28 65 D0").value_or(0), {0x0F, 0x87},
        false);

    inline Patch noclip_correction_bypass(utility::scan(utility::get_executable(), "DC 67 68 C6").value_or(0),
                                          {0xDC, 0x47}, false);

    inline Patch jump_speed(utility::scan(utility::get_executable(), "0F 28 05 ? ? ? ? ? 29 40 40").value_or(0),
                            {0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, false);

    inline Patch noclip_camera(utility::scan(utility::get_executable(), "0F 29 01 C7 41 34 00 00 00 00 0F").value_or(0),
                               {0x90, 0x90, 0x90}, false);

    inline Patch glider_never_down(
        utility::scan(utility::get_executable(), "D8 0D ? ? ? ? D9 EE D9 C9 DB F1 DD D9").value_or(0),
        {0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, false);

    inline Patch anti_knockback(utility::scan(utility::get_executable(), "0F 58 08 0F 2E").value_or(0),
                                {0x90, 0x90, 0x90}, false);

} // namespace rooLick::trove
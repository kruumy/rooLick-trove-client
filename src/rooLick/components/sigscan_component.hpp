#pragma once

#include "component.hpp"
#include <cstdint>
#include <libhat.hpp>

namespace rooLick::components
{
    template <hat::fixed_string signature, uintptr_t offset> class sigscan_component : public component
    {
      protected:
        uintptr_t get_sigscan_result()
        {
            if (!scan_result)
            {
                hat::scan_result result =
                    hat::find_pattern(hat::compile_signature<signature>(), ".text", hat::process::get_process_module());
                if (result.has_result())
                {
                    scan_result = reinterpret_cast<uintptr_t>(result.get()) + offset;
                }
            }
            return scan_result;
        }

      private:
        uintptr_t scan_result = 0x0;
    };
} // namespace rooLick::components
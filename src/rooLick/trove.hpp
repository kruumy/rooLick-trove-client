#pragma once
#include "log.hpp"
#include <array>
#include <cstdint>
#include <libmem/libmem.hpp>

namespace rooLick::trove
{
    inline void get_noclip()
    {
        auto process = libmem::GetProcess();
        auto main_module = libmem::FindModule(process->name.c_str());

        if (!main_module)
        {
            return;
        }

        auto sig_scan_result =
            libmem::SigScan("0F ?? F0 05 00 00 0F 28 45 E0 0F 28 65 D0", main_module->base, main_module->size);

        if (!sig_scan_result)
        {
            return;
        }

        log::debug("sig_scan_result 0x{:X}", sig_scan_result.value());
        std::array<uint8_t, 2> new_mem = {0x0F, 0x87};
        libmem::ProtMemory(sig_scan_result.value(), new_mem.size(), libmem::Prot::XRW);
        libmem::WriteMemory(sig_scan_result.value(), new_mem.data(), new_mem.size());
    }

} // namespace rooLick::trove
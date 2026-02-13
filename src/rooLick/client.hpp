#pragma once
#include "gui.hpp"
#include "input.hpp"
#include "log.hpp"
#include <imgui.h>
#include <libmem/libmem.hpp>
#include <reshade.hpp>

namespace rooLick::client
{
    inline void init()
    {
        input::keyboard.emplace_back<input::binding<int>>(
            {VK_RSHIFT, []() { gui::menu_open = !gui::menu_open; }, input::event_type::on_pressed});
        reshade::register_event<reshade::addon_event::reshade_overlay>([](reshade::api::effect_runtime* runtime) {
            input::poll_keyboard();
            input::poll_mouse();
            input::poll_gamepad();
        });
        log::info("Binds loaded!");

        reshade::register_event<reshade::addon_event::reshade_overlay>(
            [](reshade::api::effect_runtime* runtime) { gui::draw(); });

        log::info("Initialization done!");
    }

} // namespace rooLick::client
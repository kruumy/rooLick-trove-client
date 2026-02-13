#pragma once
#include "input.hpp"
#include "reshade_api_device.hpp"
#include "reshade_events.hpp"
#include <Xinput.h>
#include <imgui.h>
#include <libmem/libmem.hpp>
#include <reshade.hpp>
#include <winuser.h>

namespace rooLick_client
{
    inline bool menu_open = true;

    inline void init_device(reshade::api::device* device)
    {
        input::keyboard.emplace_back<input::binding<int>>(
            {VK_RSHIFT, []() { menu_open = !menu_open; }, input::event_type::on_pressed});

        reshade::register_event<reshade::addon_event::reshade_overlay>([](reshade::api::effect_runtime* runtime) {
            input::poll_keyboard();
            input::poll_mouse();
            input::poll_gamepad();
        });

        reshade::log::message(reshade::log::level::info, "Binds Loaded!");
    }

    inline void reshade_overlay(reshade::api::effect_runtime* runtime)
    {
        if (!menu_open)
            return;

        ImGui::PushID("rooLick-trove-client");
        if (ImGui::Begin("rooLick-trove-client", &menu_open, ImGuiWindowFlags_AlwaysAutoResize))
        {
            static bool do_noclip = false;
            if (ImGui::Checkbox("NoClip", &do_noclip))
            {
                reshade::log::message(reshade::log::level::info, libmem::GetProcess()->name.c_str());
            }

            static bool do_jumpspeed = false;
            if (ImGui::Checkbox("Jump Speed", &do_jumpspeed))
            {
            }
        }
        ImGui::End();
        ImGui::PopID();
    }
} // namespace rooLick_client
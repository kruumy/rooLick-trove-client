#pragma once
#include "components/auto_pot.hpp"
#include "components/boss_radar.hpp"
#include "components/camera_smoothing.hpp"
#include "components/chest_radar.hpp"
#include "components/component.hpp"
#include "components/debug_menu.hpp"
#include "components/esp.hpp"
#include "components/manager.hpp"
#include "components/movement_speed.hpp"
#include "components/noclip.hpp"
#include "components/patches.hpp"
#include "components/quick_freeze.hpp"
#include "components/superjump.hpp"
#include "node_browser.hpp"
#include <chrono>
#include <imgui.h>
#include <reshade.hpp>

namespace rooLick::client
{
    inline void init()
    {
        components::manager::get<components::esp>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::debug_menu>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};

        components::manager::get<components::chest_radar>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::boss_radar>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};

        components::manager::get<components::camera_smoothing>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::bypass>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::anti_knockback>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::infinite_flight>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::jump_speed>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::fast_water>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::extended_map>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::patches::noclip_camera>()->binds[XINPUT_GAMEPAD_DPAD_UP] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};

        components::manager::get<components::patches::anti_afk>()->binds[XINPUT_GAMEPAD_DPAD_DOWN] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};
        components::manager::get<components::auto_pot>()->binds[XINPUT_GAMEPAD_DPAD_DOWN] = {
            components::component::binding::TOGGLE, components::component::binding::XINPUT, nullptr};

        components::manager::get<components::movement_speed>()->binds[XINPUT_GAMEPAD_B] = {
            components::component::binding::HOLD, components::component::binding::XINPUT,
            components::manager::get<components::patches::bypass>()};

        components::manager::get<components::noclip>()->binds[XINPUT_GAMEPAD_B] = {
            components::component::binding::HOLD, components::component::binding::XINPUT,
            components::manager::get<components::patches::bypass>()};

        components::manager::get<components::quick_freeze>()->binds[XINPUT_GAMEPAD_B] = {
            components::component::binding::INVERT_HOLD, components::component::binding::XINPUT,
            components::manager::get<components::patches::bypass>()};

        components::manager::get<components::movement_speed>()->binds[XINPUT_GAMEPAD_X] = {
            components::component::binding::HOLD, components::component::binding::XINPUT,
            components::manager::get<components::patches::bypass>()};
        components::manager::get<components::superjump>()->binds[XINPUT_GAMEPAD_LEFT_THUMB] = {
            components::component::binding::HOLD, components::component::binding::XINPUT,
            components::manager::get<components::patches::bypass>()};

        reshade::register_overlay("OSD", [](reshade::api::effect_runtime* runtime) {
            auto start = std::chrono::high_resolution_clock::now();

            components::manager::render_all(runtime);

            double ms =
                std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - start).count();
            ImGui::Separator();
            ImGui::Text("Components render time: %.3f ms", ms);
        });

        reshade::register_overlay(nullptr, [](reshade::api::effect_runtime* runtime) {
            static bool node_browser_open = false;
            if (ImGui::Button("Node Browser"))
                node_browser_open = !node_browser_open;

            if (node_browser_open)
                node_browser::draw(&node_browser_open);
        });

        reshade::log::message(reshade::log::level::debug, "Initialization done!");
    }

} // namespace rooLick::client
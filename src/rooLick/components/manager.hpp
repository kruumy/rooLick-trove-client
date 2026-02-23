#pragma once

#include "component.hpp"
#include <Xinput.h>
#include <memory>
#include <optional>
#include <typeindex>
#include <unordered_map>
#pragma comment(lib, "Xinput.lib")

namespace rooLick::components::manager
{
    inline std::unordered_map<std::type_index, std::unique_ptr<component>>& registry()
    {
        static std::unordered_map<std::type_index, std::unique_ptr<component>> inst;
        return inst;
    }

    template <class T>
        requires std::derived_from<T, component>

    inline T* get()
    {
        auto& reg = registry();
        std::type_index idx(typeid(T));

        auto it = reg.find(idx);
        if (it != reg.end())
            return static_cast<T*>(it->second.get());

        reg[idx] = std::make_unique<T>();
        return static_cast<T*>(reg[idx].get());
    }

    inline void handle_binding(component* comp, component::binding& bind, bool down)
    {
        if (bind.dependent_component && !bind.dependent_component->get_enabled())
        {
            bind.prev = down;
            return;
        }

        switch (bind.event_type)
        {
        case component::binding::TOGGLE:
            if (down && !bind.prev)
                comp->toggle();
            break;

        case component::binding::HOLD:
            if (down && !bind.prev)
                comp->enable();
            else if (!down && bind.prev)
                comp->disable();
            break;
        case component::binding::INVERT_HOLD:
            if (down && !bind.prev)
                comp->disable();
            else if (!down && bind.prev)
                comp->enable();
            break;
        }

        bind.prev = down;
    }

    inline void render_all(reshade::api::effect_runtime* runtime)
    {
        std::optional<XINPUT_STATE> xinput_state{};

        for (auto& [type, comp] : registry())
        {
            for (auto& [key, binddef] : comp->binds)
            {
                switch (binddef.btn_type)
                {
                case component::binding::KEYBOARD:
                    handle_binding(comp.get(), binddef, (GetAsyncKeyState(key) & 0x8000) != 0);
                    break;
                case component::binding::XINPUT:
                    if (!xinput_state.has_value())
                    {
                        XINPUT_STATE temp;
                        if (XInputGetState(0, &temp) != ERROR_SUCCESS)
                            return;
                        xinput_state.emplace(temp);
                    }

                    handle_binding(comp.get(), binddef, (xinput_state->Gamepad.wButtons & key) != 0);
                    break;
                }
            }

            comp->render(runtime);
        }
    }
} // namespace rooLick::components::manager
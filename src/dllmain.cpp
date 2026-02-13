
#include "rooLick_client.hpp"
#include <reshade.hpp>
#include <windows.h>

extern "C" BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID)
{
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        if (!reshade::register_addon(hinstDLL))
        {
            return FALSE;
        }
        reshade::register_event<reshade::addon_event::init_device>(&rooLick_client::init_device);
        reshade::register_event<reshade::addon_event::reshade_overlay>(&rooLick_client::reshade_overlay);
        break;
    case DLL_PROCESS_DETACH:
        reshade::unregister_addon(hinstDLL);
        break;
    default:
        break;
    }

    return TRUE;
}
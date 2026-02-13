
#include "rooLick/client.hpp"
#include <processthreadsapi.h>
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
        CreateThread(
            nullptr, 0,
            [](LPVOID) -> DWORD {
                rooLick::client::init();
                return 0;
            },
            nullptr, 0, nullptr);
        break;
    case DLL_PROCESS_DETACH:
        reshade::unregister_addon(hinstDLL);
        break;
    default:
        break;
    }

    return TRUE;
}
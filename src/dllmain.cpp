
#include "rooLick/client.hpp"
#include <processthreadsapi.h>
#include <reshade.hpp>
#include <windows.h>
#include <winternl.h>

bool detach_debugger()
{
    typedef NTSTATUS(NTAPI * NtQueryInformationProcess_t)(HANDLE, PROCESSINFOCLASS, PVOID, ULONG, PULONG);
    typedef NTSTATUS(NTAPI * NtRemoveProcessDebug_t)(HANDLE, HANDLE);
    HANDLE hProcess = GetCurrentProcess();
    HANDLE hDebugObject = nullptr;
    HMODULE hNtDll = GetModuleHandleA("ntdll.dll");
    if (!hNtDll)
        return false;
    auto NtQueryInformationProcess = (NtQueryInformationProcess_t)GetProcAddress(hNtDll, "NtQueryInformationProcess");
    auto NtRemoveProcessDebug = (NtRemoveProcessDebug_t)GetProcAddress(hNtDll, "NtRemoveProcessDebug");
    if (!NtQueryInformationProcess || !NtRemoveProcessDebug)
        return false;
    NTSTATUS status =
        NtQueryInformationProcess(hProcess, static_cast<PROCESSINFOCLASS>(30), &hDebugObject, sizeof(HANDLE), nullptr);
    if (status != 0 || !hDebugObject)
        return false;
    status = NtRemoveProcessDebug(hProcess, hDebugObject);
    CloseHandle(hDebugObject);
    return (status == 0);
}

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
#ifndef NDEBUG
                detach_debugger();
#endif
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
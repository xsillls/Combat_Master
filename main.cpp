#include "Hook_d3dx11/Hook_d3dx11.h"


BOOL WINAPI DllMain(HMODULE hMod, DWORD dwReason, LPVOID lpReserved)
{
    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hMod);
        CreateThread(nullptr, 0, MainThread, hMod, 0, nullptr);
        
        break;

    case DLL_PROCESS_DETACH:
        kiero::shutdown();
        break;
    }

    return TRUE;
}
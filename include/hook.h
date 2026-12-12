#pragma once
#include <MinHook.h>

#define Hook(address, detour, orig) MH_CreateHook( \
    reinterpret_cast<LPVOID>(base_address + address), \
    reinterpret_cast<LPVOID>(&detour), \
    reinterpret_cast<LPVOID*>(&orig) \
); \
MH_EnableHook(reinterpret_cast<LPVOID>(base_address + address));


#define HookProcAddress(target, detour, orig) MH_CreateHook( \
    reinterpret_cast<LPVOID>(target), \
    reinterpret_cast<LPVOID>(&detour), \
    reinterpret_cast<LPVOID*>(&orig) \
); \
MH_EnableHook(reinterpret_cast<LPVOID>(target));

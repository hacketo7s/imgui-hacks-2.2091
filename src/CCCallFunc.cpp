#include <CCCallFunc.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

CCCallFunc* CCCallFunc::create(void* target, void* selector) {
    static auto create_func = GetProcAddress(
        globHinst_dll,
        "?create@CCCallFunc@cocos2d@@SAPEAV12@PEAVCCObject@2@P832@EAAXXZ@Z"
    );
    return reinterpret_cast<CCCallFunc*(*)(void*, void*)>(create_func)(target, selector);
}
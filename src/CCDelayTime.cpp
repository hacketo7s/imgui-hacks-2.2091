#include <CCDelayTime.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

CCDelayTime* CCDelayTime::create(float d) {
    static auto create_func = GetProcAddress(
        globHinst_dll,
        "?create@CCDelayTime@cocos2d@@SAPEAV12@M@Z"
    );
    return reinterpret_cast<CCDelayTime*(*)(float)>(create_func)(d);
}
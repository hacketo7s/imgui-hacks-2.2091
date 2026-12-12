#include <CCArray.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

CCArray* CCArray::create() {
    static auto create_func = GetProcAddress(
        globHinst_dll,
        "?create@CCArray@cocos2d@@SAPEAV12@XZ"
    );
    return reinterpret_cast<CCArray*(*)()>(create_func)();
}

void CCArray::addObject(void* object) {
    auto addObject_func = GetProcAddress(
        globHinst_dll,
        "?addObject@CCArray@cocos2d@@QEAAXPEAVCCObject@2@@Z"
    );
    return reinterpret_cast<void(*)(CCArray*, void*)>(addObject_func)(this, object);
}
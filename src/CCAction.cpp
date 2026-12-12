#include <CCAction.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

void CCAction::setTag(int nTag) {
    static auto setTag_func = GetProcAddress(
        globHinst_dll,
        "?setTag@CCAction@cocos2d@@UEAAXH@Z"
    );
    return reinterpret_cast<void(*)(CCAction*, int)>(setTag_func)(this, nTag);
}
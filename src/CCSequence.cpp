#include <CCSequence.h>
#include <CCArray.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

CCSequence* CCSequence::create(CCArray* array) {
    static auto create_func = GetProcAddress(
        globHinst_dll,
        "?create@CCSequence@cocos2d@@SAPEAV12@PEAVCCArray@2@@Z"
    );
    return reinterpret_cast<CCSequence*(*)(CCArray*)>(create_func)(array);
}
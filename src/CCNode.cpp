#define WIN32_LEAN_AND_MEAN 

#include <CCNode.h>
#include <windows.h>

extern HINSTANCE globHinst_dll;

CCAction* CCNode::getActionByTag(int tag) {
    static auto getActionByTag_func = GetProcAddress(
        globHinst_dll, 
        "?getActionByTag@CCNode@cocos2d@@QEAAPEAVCCAction@2@H@Z"
    );
    return reinterpret_cast<CCAction*(*)(CCNode*, int)>(getActionByTag_func)(this, tag);
}

void CCNode::stopAction(CCAction* action) {
    static auto stopAction_func = GetProcAddress(
        globHinst_dll,
        "?stopAction@CCNode@cocos2d@@QEAAXPEAVCCAction@2@@Z"
    );
    return reinterpret_cast<void(*)(CCNode*, CCAction*)>(stopAction_func)(this, action);
}

CCAction* CCNode::runAction(CCAction* action) {
    static auto runAction_func = GetProcAddress(
        globHinst_dll,
        "?runAction@CCNode@cocos2d@@QEAAPEAVCCAction@2@PEAV32@@Z"
    );
    return reinterpret_cast<CCAction*(*)(CCNode*, CCAction*)>(runAction_func)(this, action);
}
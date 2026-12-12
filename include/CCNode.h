#pragma once
#include "CCAction.h"

class CCNode {
public:
    CCAction* getActionByTag(int tag);
    void stopAction(CCAction* action);
    CCAction* runAction(CCAction* action);
};
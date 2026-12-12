#pragma once

#include "CCArray.h"
#include "CCAction.h"

class CCSequence : public CCAction {
public:
    static CCSequence* create(CCArray* actions);
};
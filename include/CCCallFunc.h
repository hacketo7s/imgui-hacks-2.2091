#pragma once

class CCCallFunc {
public:
    static CCCallFunc* create(void* pSelectorTarget, void* selector);
};
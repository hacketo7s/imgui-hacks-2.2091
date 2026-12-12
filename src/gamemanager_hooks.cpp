#include <hook.h>

extern uintptr_t base_address;

extern bool unlock_icons;
extern bool unlock_shops;
extern bool unlock_items;

using isIconUnlocked_t = bool(*)(void*, int, void*);
isIconUnlocked_t isIconUnlocked_o = nullptr;

using isColorUnlocked_t = bool(*)(void*, int, void*);
isColorUnlocked_t isColorUnlocked_o = nullptr;

using isItemUnlocked_t = bool(*)(void*, void*, int);
isItemUnlocked_t isItemUnlocked_o = nullptr;

using getUGV_t = bool(*)(void*, char const*);
getUGV_t getUGV_o = nullptr;

bool isIconUnlocked_h(void* ts, int id, void* type) {
    if (unlock_icons) {
        return true;
    }
    return isIconUnlocked_o(ts, id, type);
}

bool isColorUnlocked_h(void* ts, int id, void* type) {
    if (unlock_icons) {
        return true;
    }
    return isColorUnlocked_o(ts, id, type);
}

bool isItemUnlocked_h(void* ts, void* type, int id) {
    if (unlock_items) {
        return true;
    }
    isItemUnlocked_o(ts, type, id);
}

bool getUGV_h(void* ts, char const* key) {
    if (getUGV_o(ts, key) && unlock_shops) {
        return true;
    }

    // Shops:
    // 11 - Scratch Shop
    // 20 - Potbor Shop
    // 34 - Diamond Shopkeeper
    // 35 - Mechanic Shop
    return strcmp(key, "11") == 0 || strcmp(key, "20") == 0 || strcmp(key, "34") == 0 || strcmp(key, "35") == 0;
}

void gamemanager_setup() {
    Hook(0x2773d0, isIconUnlocked_h, isIconUnlocked_o)
    Hook(0x2777a0, isColorUnlocked_h, isColorUnlocked_o)
    Hook(0x27e9c0, getUGV_h, getUGV_o);
    Hook(0x2e9470, isItemUnlocked_h, isItemUnlocked_o)
}
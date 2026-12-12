#include <hook.h>

extern uintptr_t base_address;

using playDeathEffect_t = void(*)(void*);
playDeathEffect_t playDeathEffect_o = nullptr;

using playSpawnEffect_t = void(*)(void*);
playSpawnEffect_t playSpawnEffect_o = nullptr;

extern bool no_death_effect;
extern bool no_respawn_flash;

void playDeathEffect_h(void* ts) {
    if (!no_death_effect) {
        playDeathEffect_o(ts);
    }
    return;
}

void playSpawnEffect_h(void* ts) {
    if (!no_respawn_flash) {
        playSpawnEffect_o(ts);
    }
    return;
}

void playerobject_setup() {
    Hook(0x4dd160, playDeathEffect_h, playDeathEffect_o)
    Hook(0x4f5710, playSpawnEffect_h, playSpawnEffect_o)
}
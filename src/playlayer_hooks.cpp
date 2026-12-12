#include <CCNode.h>
#include <hook.h>
#include <CCArray.h>
#include <CCDelayTime.h>
#include <CCSequence.h>
#include <CCCallFunc.h>

using destroyPlayer_t = void(*)(void*, void*, void*);
using plInit_t = bool(*)(void*, void*, bool);

destroyPlayer_t destroyPlayer_o = nullptr;
plInit_t plInit_o = nullptr;

extern uintptr_t base_address;
extern bool noclip;
extern float respawn_delay;

void* anticheat_object = nullptr;

bool plInit_h(void* ts, void* level, bool dont) {
    anticheat_object = nullptr;
    return plInit_o(ts, level, dont);
}

void destroyPlayer_h(CCNode* ts, void* player, void* object) {
    if (!anticheat_object) {
        anticheat_object = object;
    }

    if (object == anticheat_object) {
        destroyPlayer_o(ts, player, object);
    }

    if (!noclip) {
        destroyPlayer_o(ts, player, object);

        if (auto respawnSequence = ts->getActionByTag(0x10)) {
            ts->stopAction(respawnSequence);
            auto array = CCArray::create();
            array->addObject(
                CCDelayTime::create(respawn_delay)
            );
            array->addObject(
                CCCallFunc::create(
                    ts, 
                    reinterpret_cast<void*>(base_address + 0x518a30)
                )
            );
            auto* newSequence = CCSequence::create(array);
            newSequence->setTag(0x10);
            ts->runAction(newSequence);
        }

    }
}

void playlayer_setup() {
    Hook(0x512390, destroyPlayer_h, destroyPlayer_o)
    Hook(0x5039e0, plInit_h, plInit_o)
}
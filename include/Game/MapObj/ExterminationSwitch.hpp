#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include <decomp.h>

class LiveActorGroup;

/// @brief A controller that activates a switch once all linked and compatible objects have been killed.
class ExterminationSwitch : public LiveActor {
public:
    /// @brief Creates a new `ExterminationSwitch`.
    /// @param pName A pointer to the null-terminated name of the object.
    ExterminationSwitch(const char* pName);

    /// @brief Initializes the `ExterminationSwitch` and connects it to the scene.
    /// @param rIter An iterator over some `JMapInfo` related to the object.
    virtual void init(const JMapInfoIter& rIter);

    void exeWatching();
    void exeAppear();
    void exeAppearStar();
    void exeSwitchOn();

    s32 getObjectCount() {
        return mObjects->mObjectCount;
    }

    /// @brief A pointer to the group of objects linked to the extermination switch.
    /* 0x90 */ LiveActorGroup* mObjects;

    /* 0x94 */ unk4_t _94;

    /// @brief The delay until the switch gets activated. Default is 0.
    /* 0x98 */ s32 mActivationDelay;

    /// @brief If `true`, the counter layout will be shown; if `false`, it will be hidden.
    /* 0x9C */ bool mShowCounter;
};

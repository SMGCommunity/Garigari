#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"

class LiveActorGroup;

/// @brief A controller that activates a switch once all linked and compatible objects have been killed.
class ExterminationSwitch : public LiveActor {
public:
    /// @brief The identifier of a behavior that will occur once all an `ExterminationSwitch`'s objects have been killed.
    enum OnActivate {
        /// @brief When the `ExterminationSwitch` is activated, Switch A will be turned on.
        /* 0x0 */ OnActivate_OnSwitchA,

        /// @brief When the `ExterminationSwitch` is activated, a Power Star will appear.
        /* 0x1 */ OnActivate_AppearPowerStar,
    };

    /// @brief Creates a new `ExterminationSwitch`.
    /// @param pName A pointer to the null-terminated name of the object.
    ExterminationSwitch(const char* pName);

    /// @brief Initializes the `ExterminationSwitch` and connects it to the scene.
    /// @param rIter An iterator over some `JMapInfo` related to the object.
    virtual void init(const JMapInfoIter& rIter);

    /// @brief Continuously updates the number of remaining objects.
    void exeWatching();

    /// @brief Immediately sets the switch to its "watching" state.
    void exeAppear();

    /// @brief Requests that a Power Star appear and kills the extermination switch.
    void exeAppearStar();

    /// @brief Turns on Switch A and kills the extermination switch.
    void exeSwitchOn();

    /// @brief Returns the number of objects linked to the extermination switch.
    /// @return The number of objects linked to the extermination switch.
    s32 getObjectCount() {
        return mObjects->mObjectCount;
    }

    /// @brief A pointer to the group of objects linked to the extermination switch.
    /* 0x90 */ LiveActorGroup* mObjects;

    /// @brief Determines what happens when the extermination switch is activated.
    /* 0x94 */ OnActivate mOnActivate;

    /// @brief The delay until the extermination switch gets activated. Default is 0.
    /* 0x98 */ s32 mActivationDelay;

    /// @brief If `true`, the counter layout will be shown; if `false`, it will be hidden.
    /* 0x9C */ bool mShowCounter;
};

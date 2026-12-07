#pragma once

#include "Game/LiveActor/LiveActor.hpp"

/// @brief A controller that activates SW_A once the specified number of frames have elapsed. SW_B needs to be triggered in order for it to start
/// counting down the frames. The countdown will reset when SW_B gets activated again.
class TimerSwitch : public LiveActor {
public:
    /// @brief Creates a new `TimerSwitch` instance.
    /// @param pName A pointer to the null-terminated name of the object.
    TimerSwitch(const char* pName);

    /// @brief Initiates this `TimerSwitch` and its properties using the information from the provided `JMapInfo`.
    /// @param rIter A reference to an iterator through some `JMapInfo`.
    virtual void init(const JMapInfoIter& rIter);

    /// @brief Starts the timer if it hasn't been started already. If the timer has run out, activates or deactivates SW_A.
    virtual void control();

    /// @brief The time in frames to be elapsed before SW_A gets activated or deactivated.
    /* 0x90 */ s32 mWaitFrames;

    /// @brief The number of frames still left on the timer before SW_A gets activated or deactivated. If the timer hasn't started yet, this value is
    /// -1. One the timer has elapsed, this value is 0.
    /* 0x94 */ s32 mRemainingFrames;

    /// @brief If set, SW_A will be deactivated instead of getting activated.
    /* 0x98 */ bool mNegateOutput;
};

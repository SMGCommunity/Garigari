#pragma once

#include "Game/Screen/LayoutActor.hpp"

/// @brief A screen layout object that displays a countdown towards the start of some sort of race.
class StartCountdownLayout : public LayoutActor {
public:
    /// @brief Creates a new `StartCountdownLayout`.
    StartCountdownLayout();

    /// @brief Initializes the `StartCountdownLayout`, places it into the scene, and begins the countdown.
    /// @param rIter A reference to an iterator over a `JMapInfo` about the object. It goes unused.
    virtual void init(const JMapInfoIter& rIter);

    /// @brief Causes the `StartCountdownLayout` to appear. Also begins the countdown.
    virtual void appear();

    /// @brief Returns whether the countdown has ended and the race has started.
    /// @return `true` if the race has started; `false` otherwise.
    bool isStart() const;

    /// @brief While the countdown is still going, this function is executed every frame. It will start the countdown animation at the beginning of
    /// the countdown, initiate the minigame BGM partway through, and switch the `StartCountdownLayout` to the "Start" state at the end.
    void exeCountdown();

    /// @brief Once the countdown has ended and the race has started, this function is executed every frame. It will start the "Start" animation when
    /// it's first called. Once the animation ends, it will hide the `StartCountdownLayout`.0
    void exeStart();
};

#pragma once

#include "Game/Screen/LayoutActor.hpp"

/// @brief A screen layout object that displays a countdown towards the start of an event.
class StartCountdownLayout : public LayoutActor {
public:
    /// @brief Creates a new `StartCountdownLayout`.
    StartCountdownLayout();

    /// @brief Initializes the `StartCountdownLayout`, places it  into the scene, and begins the countdown.
    /// @param rIter Unused.
    virtual void init(const JMapInfoIter& rIter);

    /// @brief Begins the countdown.
    virtual void appear();

    /// @brief Returns whether the countdown has ended and the event has started.
    /// @return `true` if the countdown has ended; `false` otherwise.
    bool isStart() const;

    /// @brief This function is executed while the countdown is still going. It will start the countdown animation at the beginning of
    /// the countdown, initiate the minigame BGM partway through, and switch to the "Start" state at the end.
    void exeCountdown();

    /// @brief This function is executed once the countdown has ended and the race has started. It will start the "Start" animation when
    /// it's first called. Once the animation ends, it will hide this instance.
    void exeStart();
};

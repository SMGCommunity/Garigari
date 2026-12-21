#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <revolution.h>

class LayoutActor;
class RumbleCalculator;

class CountUpPaneRumbler {
public:
    /// @brief Creates a new `CountUpPaneRumbler`.
    /// @param pHost The pointer to the owning actor instance.
    /// @param pPaneName The pointer to the null-terminated name of the pane.
    /// @param amplitude A measure of how far the `CountUpPaneRumbler` moves when it rumbles.
    CountUpPaneRumbler(LayoutActor* pHost, const char* pPaneName, f32 amplitude);

    void update();
    void start();
    void reset();
    bool isRumbling() const;
    void connectPane(LayoutActor*, const char*);

private:
    /* 0x0 */ RumbleCalculator* mRumbleCalculator;
    /* 0x4 */ TVec2f mPosition;
};

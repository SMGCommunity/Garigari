#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <revolution.h>

class LayoutActor;
class RumbleCalculator;

class CountUpPaneRumbler {
public:
    CountUpPaneRumbler(LayoutActor*, const char*, f32);

    void update();
    void start();
    void reset();
    bool isRumbling() const;
    void connectPane(LayoutActor*, const char*);

    /* 0x0 */ RumbleCalculator* mRumbleCalculator;
    /* 0x4 */ TVec2f mPosition;
};

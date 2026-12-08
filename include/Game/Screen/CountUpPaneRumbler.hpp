#pragma once

#include <revolution.h>
#include <decomp.h>

class LayoutActor;

class CountUpPaneRumbler {
public:
    CountUpPaneRumbler(LayoutActor*, const char*, f32);

    void update();
    void start();
    void reset();
    bool isRumbling();
    void connectPane(LayoutActor*, const char*);

    /* 0x0 */ unk4_t _0;
    /* 0x4 */ f32 _4;
};

#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <revolution.h>

class RumbleCalculator {
public:
    RumbleCalculator(f32, f32, f32, u32);

    virtual void calcValues(TVec3f*, const TVec3f&) = 0;

    void start(u32);
    void calc();
    void reset();

    bool isRumbling() const {
        return mTimeElapsed < mDuration;
    }

    /* 0x04 */ u32 mTimeElapsed;
    /* 0x08 */ u32 mDuration;
    /* 0x0C */ TVec3f _C;
    /* 0x18 */ f32 mFrequency;
    /* 0x1C */ f32 mPhaseOffset;
    /* 0x20 */ f32 mAmplitude;
};

class RumbleCalculatorCosMultLinear : public RumbleCalculator {
public:
    RumbleCalculatorCosMultLinear(f32, f32, f32, u32);

    virtual void calcValues(TVec3f*, const TVec3f&);
};

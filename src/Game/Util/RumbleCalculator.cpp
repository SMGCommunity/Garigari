#include "Game/Util/RumbleCalculator.hpp"
#include "Game/Util/MathUtil.hpp"

RumbleCalculator::RumbleCalculator(f32 frequency, f32 phaseOffset, f32 amplitude, u32 duration)
    : mTimeElapsed(duration), mDuration(duration), _C(0.0f, 0.0f, 0.0f), mFrequency(frequency), mPhaseOffset(phaseOffset), mAmplitude(amplitude) {
}

void RumbleCalculator::start(u32 num) {
    if (num != 0) {
        mDuration = num;
    }

    mTimeElapsed = 0;
    _C.set(0.0f);
}

void RumbleCalculator::calc() {
    if (!isRumbling()) {
        _C.zero();
        return;
    }

    f32 progress = static_cast< f32 >(mTimeElapsed) / static_cast< f32 >(mDuration);
    f32 attenuation = 1.0f + -progress;

    TVec3f phases;
    phases.x = mFrequency * (progress * MR::pi2());
    phases.y = phases.x + mPhaseOffset;
    phases.z = phases.y + mPhaseOffset;
    calcValues(&_C, phases);

    mTimeElapsed++;
    _C.scale(attenuation * mAmplitude);
}

void RumbleCalculator::reset() {
    mTimeElapsed = mDuration;
    _C.zero();
}

RumbleCalculatorCosMultLinear::RumbleCalculatorCosMultLinear(f32 frequency, f32 phaseOffset, f32 amplitude, u32 duration)
    : RumbleCalculator(frequency, phaseOffset, amplitude, duration) {
}

void RumbleCalculatorCosMultLinear::calcValues(TVec3f* pDst, const TVec3f& rPhases) {
    pDst->set< f32 >(JMACosRadian(rPhases.x), JMACosRadian(rPhases.y), JMACosRadian(rPhases.z));
}

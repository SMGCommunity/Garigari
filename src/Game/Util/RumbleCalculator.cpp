#include "Game/Util/RumbleCalculator.hpp"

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
    // FIXME
    // decomp.me: https://decomp.me/scratch/RqBTt
    // At instruction 0x84, f3 and f1 are being multiplied in the wrong order, and I have no clue why.
    // f3 is supposed to contain progress, and f1 is supposed to contain TWO_PI.
    // I EXPLICITLY wrote progress * TWO_PI in my code, so this should compile to fmuls f1, f3, f1, right?
    // But INSTEAD, it acts as if I wrote TWO_PI * progress and compiles as fmuls f1, f1, f3.

    if (!isRumbling()) {
        _C.zero();
        return;
    }

    f32 progress = static_cast< f32 >(mTimeElapsed) / static_cast< f32 >(mDuration);
    f32 attenuation = 1.0f + -progress;

    TVec3f phases;
    phases.x = mFrequency * (progress * TWO_PI);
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
    // FIXME
    // decomp.me: https://decomp.me/scratch/QQa9j
    // TVec3f::set is being inlined, but it shouldn't be.

    pDst->set(JMACosRadian(rPhases.x), JMACosRadian(rPhases.y), JMACosRadian(rPhases.z));
}

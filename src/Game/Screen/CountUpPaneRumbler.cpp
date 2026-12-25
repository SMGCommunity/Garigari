#include "Game/Screen/CountUpPaneRumbler.hpp"
#include "Game/Screen/LayoutActor.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/RumbleCalculator.hpp"
#include "math_types.hpp"

namespace {
    const f32 sRumbleFreq = 2.0f;
    const f32 sRumbleAmp = 8.0f;
    const s32 sRumbleFrame = 15;
};  // namespace

CountUpPaneRumbler::CountUpPaneRumbler(LayoutActor* pHost, const char* pPaneName, f32 amplitude) : mRumbleCalculator(), mPosition(0.0f, 0.0f) {
    mRumbleCalculator = new RumbleCalculatorCosMultLinear(::sRumbleFreq, HALF_PI, (amplitude < 0.0f) ? ::sRumbleAmp : amplitude, ::sRumbleFrame);

    connectPane(pHost, pPaneName);
}

void CountUpPaneRumbler::update() {
    mRumbleCalculator->calc();
    mPosition.set(0.0f, mRumbleCalculator->_C.y);
}

void CountUpPaneRumbler::start() {
    mRumbleCalculator->start(0);
}

void CountUpPaneRumbler::reset() {
    mRumbleCalculator->reset();
}

bool CountUpPaneRumbler::isRumbling() const {
    return mRumbleCalculator->isRumbling();
}

void CountUpPaneRumbler::connectPane(LayoutActor* pHost, const char* pPaneName) {
    MR::createAndAddPaneCtrl(pHost, pPaneName, 1);
    MR::setFollowPos(&mPosition, pHost, pPaneName);
    MR::setFollowTypeAdd(pHost, pPaneName);
}

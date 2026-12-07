#include "Game/Map/TimerSwitch.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

TimerSwitch::TimerSwitch(const char* pName) : LiveActor(pName), mWaitFrames(-1), mRemainingFrames(-1), mNegateOutput(0) {
}

void TimerSwitch::init(const JMapInfoIter& rIter) {
    MR::connectToSceneMapObjMovement(this);

    MR::getJMapInfoArg0NoInit(rIter, &mWaitFrames);
    MR::getJMapInfoArg1NoInit(rIter, &mNegateOutput);

    MR::needStageSwitchWriteA(this, rIter);
    MR::needStageSwitchReadB(this, rIter);

    MR::invalidateClipping(this);
    makeActorAppeared();
}

void TimerSwitch::control() {
    if (mRemainingFrames < 0 && MR::isOnSwitchB(this)) {
        mRemainingFrames = mWaitFrames;
    }

    if (mRemainingFrames > 0) {
        mRemainingFrames--;

        if (mRemainingFrames > 0) {
            return;
        }

        if (mNegateOutput) {
            MR::offSwitchA(this);
        } else {
            MR::onSwitchA(this);
        }

        kill();
    }
}

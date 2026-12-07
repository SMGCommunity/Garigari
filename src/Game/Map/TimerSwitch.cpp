#include "Game/Map/TimerSwitch.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

TimerSwitch::TimerSwitch(const char* pName) : LiveActor(pName), mTimeLimit(-1), mTimeLeft(-1), mNegateOutput(0) {
}

void TimerSwitch::init(const JMapInfoIter& rIter) {
    MR::connectToSceneMapObjMovement(this);

    MR::getJMapInfoArg0NoInit(rIter, &mTimeLimit);
    MR::getJMapInfoArg1NoInit(rIter, &mNegateOutput);

    MR::needStageSwitchWriteA(this, rIter);
    MR::needStageSwitchReadB(this, rIter);

    MR::invalidateClipping(this);
    makeActorAppeared();
}

void TimerSwitch::control() {
    if (mTimeLeft < 0 && MR::isOnSwitchB(this)) {
        mTimeLeft = mTimeLimit;
    }

    if (mTimeLeft > 0) {
        mTimeLeft--;

        if (mTimeLeft > 0) {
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

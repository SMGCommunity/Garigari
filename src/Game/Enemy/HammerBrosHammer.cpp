#include "Game/Enemy/HammerBrosHammer.hpp"

#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorAnimUtil.hpp"
#include "Game/Util/ActorInitUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorStateUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"


namespace NrvHammerBrosHammer {
    NEW_NERVE(HammerBrosHammerNrvWait, HammerBrosHammer, Wait);
    NEW_NERVE(HammerBrosHammerNrvSpin, HammerBrosHammer, Spin);
    NEW_NERVE(HammerBrosHammerNrvYoshiTongue, HammerBrosHammer, YoshiTongue);
    NEW_NERVE(HammerBrosHammerNrvYoshiEaten, HammerBrosHammer, YoshiEaten);
    NEW_NERVE(HammerBrosHammerNrvYoshiShot, HammerBrosHammer, YoshiShot);
    NEW_NERVE(HammerBrosHammerNrvSupportFreeze, HammerBrosHammer, SupportFreeze);
}

HammerBrosHammer::HammerBrosHammer(const char* pName) : HammerBrosProjectile(pName), mSupportFreeze() {

}

void HammerBrosHammer::init(const JMapInfoIter& rIter) {
    MR::initActor(this, rIter, "HammerBrosHammer", false);
    HammerBrosProjectile::init(rIter);
    initNerve(GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvWait), 1);
    mSupportFreeze = new WalkerStateBindStarPointer(this, mAnimScaleCtrl);
    MR::initActorState(this, mSupportFreeze, GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvSupportFreeze), "SupportFreeze");
    // TODO: Unknown function call
    makeActorDead();
}

void HammerBrosHammer::appear() {
    HammerBrosProjectile::appear();
    setNerve(GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvWait));
    MR::startAction(this, "Nornal");
    MR::showModel(this);
}

void HammerBrosHammer::kill() {
    LiveActor::kill();

    if (isNerve(GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvYoshiTongue))) {
        // TODO: Unknown function call
    }
}

void HammerBrosHammer::control() {
    HammerBrosProjectile::control();

    if (isNerve(GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvSpin)) && mSupportFreeze->tryStartPointBind()) {
        setNerve(GET_NERVE(HammerBrosHammer, HammerBrosHammerNrvSupportFreeze));
    }
}

// HammerBrosHammer::appear(const TVec3f*, const TVec3f*);


void HammerBrosHammer::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::tryStartActionNotPlaying(this, "Normal");
        MR::offBind(this);
    }
    mScale.x = MR::clamp(mScale.x + 1.0f, 0.0f, 1.0f); // TODO: The 1.0f is loaded twice. why?
    TVec3f scale = TVec3f(mScale.x);
    MR::setScale(this, scale);
}

void HammerBrosHammer ::exeSpin() {
    if (MR::isFirstStep(this)) {
        _B4 = false;
        if (MR::tryStartActionNotPlaying(this, "Spin")) {
            s32 frame = 1;
            MR::setBckFrame(this, static_cast< f32 >(frame));
        }
    }

    if (MR::isGreaterStep(this, 10) && MR::isNoBind(this)) {
        MR::onBind(this);
    }

    mScale *= 0.15f;
    mScale.x = MR::clamp(mScale.x, 0.0f, 1.0f);
    TVec3f scale = TVec3f(mScale.x);
    MR::setScale(this, scale);

    if (MR::isBinded(this) || MR::isGreaterStep(this, 240)) {
        if (MR::isBinded(this)) {
            MR::sendMsgToBindedSensor(8, getSensor(nullptr)); // TODO: Replace with ACTMES
        }
        // TODO: Unknown function call
        kill();
    }
}
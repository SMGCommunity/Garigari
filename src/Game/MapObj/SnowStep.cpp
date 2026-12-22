#include "Game/MapObj/SnowStep.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Util/ActionSoundUtil.hpp"
#include "Game/Util/ActorAnimUtil.hpp"
#include "Game/Util/ActorInitUtil.hpp"
#include "Game/Util/JMapInfo.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MtxUtil.hpp"

namespace NrvSnowStep {
    NEW_NERVE(SnowStepNrvExtend, SnowStep, Extend);
    NEW_NERVE(SnowStepNrvWait, SnowStep, Wait);
    NEW_NERVE(SnowStepNrvShrink, SnowStep, Shrink);
};  // namespace NrvSnowStep

SnowStep::SnowStep(const char* pName)
    : LiveActor(pName), mRotateQuat(0.0f, 1.0f), mExtendStep(10), mWaitStep(60), mShrinkStep(60), mTargetScale(100.0f), mCollisionScale(1.0f) {
    mCollisionMtx.identity();
}

void SnowStep::init(const JMapInfoIter& rIter) {
    MR::initActor(this, "SnowStep", false);
    MR::initCollisionParts(this, "SnowStep", getSensor(nullptr), mCollisionMtx);
    initNerve(GET_NERVE(SnowStep, SnowStepNrvWait));
    MR::invalidateClipping(this);
    makeActorDead();
}

void SnowStep::appearSnowStep(const TVec3f& rPos, const TVec3f& rUp, s32 extendStep, s32 waitStep, s32 shrinkStep, f32 scale) {
    mTargetScale = scale;
    mExtendStep = extendStep;
    mWaitStep = waitStep;
    mShrinkStep = shrinkStep;

    setNerve(GET_NERVE(SnowStep, SnowStepNrvExtend));
    MR::setPosition(this, rPos + rUp * 20.0f);
    MR::setScale(this, 0.01f);
    MR::makeQuatUpNoSupport(&mRotateQuat, rUp);
    appear();
}

void SnowStep::control() {
}

void SnowStep::calcAndSetBaseMtx() {
    MR::setBaseTRMtx(this, mRotateQuat);
    mCollisionMtx.set(getBaseMtx());
    MR::preScaleMtx(mCollisionMtx, mCollisionScale);
}

void SnowStep::exeExtend() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Extend");
        MR::startActionSound(this, "Extend");
        mCollisionScale = mTargetScale / 100.0f;
    }

    MR::setScale(this, MR::calcNerveEaseOutValue(this, mExtendStep, 1.0f, mTargetScale) / 100.0f);

    if (MR::isGreaterStep(this, mExtendStep)) {
        setNerve(GET_NERVE(SnowStep, SnowStepNrvWait));
    }
}

void SnowStep::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Wait");
        MR::setScale(this, mTargetScale / 100.0f);
        mCollisionScale = mTargetScale / 100.0f;
    }

    if (MR::isGreaterStep(this, mWaitStep)) {
        setNerve(GET_NERVE(SnowStep, SnowStepNrvShrink));
    }
}

void SnowStep::exeShrink() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Shrink");
    }

    f32 scale = MR::calcNerveEaseOutValue(this, mShrinkStep, mTargetScale, 1.0f);
    MR::setScale(this, scale / 100.0f);

    mCollisionScale = scale / 100.0f;
    if (MR::isGreaterStep(this, mShrinkStep)) {
        MR::startDeathReaction(this);
        MR::startActionSound(this, "Shrink");
        kill();
    }
}

u32 SnowStep::getSensorType() {
    return 82;
}

SnowStepHolder::SnowStepHolder() : DeriveActorGroup< SnowStep >("雪足場管理", 256) {
    for (s32 i = 0; i < 256; ++i) {
        SnowStep* step = new SnowStep("雪足場");
        step->initWithoutIter();
        registerActor(step);
    }
}

void MR::createSnowStepHolder() {
    MR::createSceneObj(SceneObj_SnowStepHolder);
}

bool MR::appearSnowStep(TVec3f& rPos, TVec3f& rUp, s32 extendStep, s32 waitStep, s32 shrinkStep, f32 scale) {
    SnowStepHolder* pHolder = MR::getSceneObj< SnowStepHolder >(SceneObj_SnowStepHolder);
    SnowStep* pSnowStep = pHolder->getDeadMember();

    if (pSnowStep == nullptr) {
        return false;
    }

    pSnowStep->appearSnowStep(rPos, rUp, extendStep, waitStep, shrinkStep, scale);
    return true;
}

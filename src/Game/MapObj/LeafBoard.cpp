#include "Game/MapObj/LeafBoard.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/WaterInfo.hpp"
#include "Game/Util/ActionSoundUtil.hpp"
#include "Game/Util/ActorAnimUtil.hpp"
#include "Game/Util/ActorInitUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/Color.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <decomp.h>

EXTERN_UNKNOWN_FUNC(void, 8000E670, TVec3f*, LiveActor*, const TVec3f&, bool)
EXTERN_UNKNOWN_FUNC(f32, 800124F0, LiveActor*, const TVec3f&)

bool calcBounce(LeafBoard* pLeafBoard, const char* pShadowName, f32 num1, f32 num2, f32 num3) {
    f32 scaleGravity = 100000.0f;
    bool ignoreShadowProjectionLength = false;
    TVec3f position;
    position.set(pLeafBoard->mPosition + pLeafBoard->mGravity * num1);
    WaterInfo waterInfo;

    if (MR::getWaterAreaObj(&waterInfo, position) && MR::getWaterAreaInfo(&waterInfo, position, pLeafBoard->mGravity, false)) {
        ignoreShadowProjectionLength = true;
        scaleGravity = num1 - waterInfo.mCamWaterDepth;
    }

    if (pShadowName != nullptr) {
        if (MR::isShadowProjected(pLeafBoard, pShadowName)) {
            f32 shadowProjectionLength = MR::getShadowProjectionLength(pLeafBoard, pShadowName);
            if (!ignoreShadowProjectionLength || shadowProjectionLength < scaleGravity) {
                scaleGravity = shadowProjectionLength;
            }
        }
    } else if (MR::isShadowProjectedAny(pLeafBoard)) {
        f32 shadowProjectionLength = MR::getShadowNearProjectionLength(pLeafBoard);
        if (!ignoreShadowProjectionLength || shadowProjectionLength < scaleGravity) {
            scaleGravity = shadowProjectionLength;
        }
    }

    scaleGravity -= num1;

    MR::addVelocityToGravity(pLeafBoard, num2 * MR::normalizeAbs(scaleGravity, -num3, num3));
    return true;
}

namespace NrvLeafBoard {
    NEW_NERVE(LeafBoardNrvWait, LeafBoard, Wait);
    NEW_NERVE(LeafBoardNrvPlayerOn, LeafBoard, PlayerOn);
    NEW_NERVE(LeafBoardNrvMove, LeafBoard, Move);
};  // namespace NrvLeafBoard

LeafBoard::LeafBoard(const char* pName)
    : LiveActor(pName), mRotateQuat(0.0f, 0.0f, 0.0f, 1.0f), mUp(0.0f, 1.0f, 0.0f), mPlayerPos(0.0f, 0.0f, 0.0f), mShadowPos(0.0f, 0.0f, 0.0f),
      mShadowNormal(0.0f, 1.0f, 0.0f), mShadowAlpha(), _104(), _108() {
    mMtx.identity();
}

void LeafBoard::init(const JMapInfoIter& rIter) {
    MR::initActor(this, rIter, "LeafBoard", false);

    MR::makeQuatFromRotate(&mRotateQuat, this);

    MR::setBinderExceptSensorType(this, ATYPE_LEAF_BOARD_BIND);

    MR::excludeCalcShadowToMyCollision(this, nullptr);

    MR::setShadowSurfaceOvalColor(this, "Water", Color8(0, 64, 64, 128));
    MR::setShadowSurfaceOvalAlpha(this, "Water", 64);
    MR::setShadowProjectionPtr(this, "Water", &mShadowPos, &mShadowNormal);
    MR::setShadowSurfaceOvalAlpha(this, "Water", static_cast< u8 >(mShadowAlpha));

    MR::setEffectHostMtx(this, "Ripple", mMtx);
    MR::emitEffect(this, "Ripple");

    initNerve(GET_NERVE(LeafBoard, LeafBoardNrvWait));
    makeActorAppeared();
}

void LeafBoard::initAfterPlacement() {
    MR::invalidateCollisionParts(this);
    MR::trySetMoveLimitCollision(this);
    MR::validateCollisionParts(this);
}

void LeafBoard::control() {
    _108 = false;

    if (_104 > 0) {
        _104--;
    }

    MR::turnQuatYDirRate(&mRotateQuat, mRotateQuat, mUp, 0.03f);

    updateShadow();

    MR::makeMtxUpNoSupportPos(&mMtx, mShadowNormal, mShadowPos);

    startSound();
}

void LeafBoard::updateShadow() {
    TVec3f position;
    position.set(mPosition + mGravity * 500.0f);
    mShadowAlpha = 0.0f;
    WaterInfo waterInfo;

    if (MR::getWaterAreaObj(&waterInfo, position)) {
        if (!MR::getWaterAreaInfo(&waterInfo, position, mGravity, false)) {
            return;
        }

        mShadowPos.set(waterInfo.mSurfacePos);
        mShadowNormal.set(waterInfo.mSurfaceNormal);

        mShadowAlpha = 64.0f;
        MR::validateShadow(this, "Water");
    } else {
        MR::invalidateShadow(this, "Water");
    }
}

void LeafBoard::calcAndSetBaseMtx() {
    MR::setBaseTRMtx(this, mRotateQuat);
}

void LeafBoard::startSound() {
    f32 velocityLength = MR::calcVelocityLength(this);

    if (velocityLength <= 8.0f) {
        MR::startActionSound(this, "Waiting");
    }

    if (velocityLength > 1.0f && velocityLength < 16.0f) {
        f32 linerValue;
        if (velocityLength < 13.0f) {
            linerValue = MR::getLinerValueFromMinMax(velocityLength, 1.0f, 8.0f, 0.1f, 1.0f);
        } else {
            linerValue = MR::getLinerValueFromMinMax(velocityLength, 13.0f, 16.0f, 1.0f, 0.0f);
        }

        MR::startActionSound(this, "MoveSlow", 1000.0f * linerValue);
    }

    if (velocityLength > 8.0f) {
        MR::startActionSound(this, "MoveMiddle", 1000.0f * MR::getLinerValueFromMinMax(velocityLength, 8.0f, 16.0f, 0.1f, 1.0f));
    }

    if (velocityLength > 13.0f) {
        MR::startActionSound(this, "MoveMidHigh", 1000.0f * MR::getLinerValueFromMinMax(velocityLength, 13.0f, 16.0f, 0.1f, 1.0f));
    }

    if (velocityLength > 16.0f) {
        MR::startActionSound(this, "MoveFast", 1000.0f * MR::getLinerValueFromMinMax(velocityLength, 16.0f, 27.0f, 0.1f, 1.0f));
    }

    if (velocityLength > 22.0f) {
        MR::startActionSound(this, "MoveWind", 1000.0f * MR::getLinerValueFromMinMax(velocityLength, 22.0f, 50.0f, 0.1f, 1.0f));
    }
}

bool LeafBoard::driftWall() {
    if (MR::isBindedWall(this)) {
        f32 f31 = fn_800124F0(this, -MR::getWallNormal(this));

        if (f31 > 5.0f) {
            MR::startAction(this, "Reaction");
            MR::startHitReaction(this, "ぶつかり");
            MR::startActionSound(this, "HitWall", 100.0f * f31);
        }
    }

    return MR::reboundVelocityFromEachCollision(this, 0.0f, 0.3f, 0.0f, 2.0f);
}

void LeafBoard::attackSensor(HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isSensorType(pReceiver, ATYPE_LEAF_BOARD_BIND)) {
        MR::sendMsgPushAndKillVelocityToTarget(this, pReceiver, pSender);
    }
}

bool LeafBoard::receiveMsgPush(HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isSensorEnemy(pSender) || MR::isSensorNpc(pSender) || MR::isSensorMapObj(pSender) || MR::isSensorRide(pSender)) {
        f32 f31 = 6.0f;

        if (MR::isSensorType(pSender, ATYPE_LEAF_BOARD_BIND)) {
            f31 = 4.0f;
        }

        TVec3f horizon;
        MR::calcSensorHorizonNormalize(&horizon, mGravity, pSender, pReceiver);

        if (mVelocity.dot(horizon) < f31) {
            MR::addVelocity(this, horizon * f31);
        }

        MR::startAction(this, "Reaction");
        MR::startHitReaction(this, "ぶつかり");
        MR::startActionSound(this, "HitWall", 800);
        return true;
    }

    return false;
}

bool LeafBoard::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgFloorTouch(msg)) {
        mPlayerPos.set(*MR::getPlayerPos());
        _108 = true;
        _104 = 60;
    }

    return false;
}

void LeafBoard::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Wait");
    }

    mUp.set(-mGravity);
    calcBounce(this, nullptr, 40.0f, 0.2f, 50.0f);
    MR::attenuateVelocity(this, 0.96f);

    if (_104 > 0) {
        setNerve(GET_NERVE(LeafBoard, LeafBoardNrvPlayerOn));
    }
}

void LeafBoard::exePlayerOn() {
    mUp.set(-mGravity);
    calcBounce(this, nullptr, 100.0f, 0.4f, 40.0f);
    MR::attenuateVelocity(this, 0.992f);
    driftWall();

    if (MR::isGreaterStep(this, 30)) {
        setNerve(GET_NERVE(LeafBoard, LeafBoardNrvMove));
    }
}

void LeafBoard::exeMove() {
    TVec3f var_38 = -mGravity;
    TVec3f var_2C(var_38);
    f32 angle = 0.97f;
    f32 f30 = 0.0f;
    TVec3f var_20(f30, f30, f30);

    if (_108) {
        fn_8000E670(&var_20, this, mPlayerPos, false);
        f30 = MR::normalize(var_20.length(), 100.0f, 150.0f);
        angle = MR::getLinerValue(f30, 1.0f, 0.97f, 1.0f);

        if (MR::normalizeOrZero(&var_20)) {
            var_2C.set(var_38);
        } else {
            var_2C.set(var_20);
        }
    }

    MR::turnVecToVecCos(&mUp, var_38, var_2C, angle, mGravity);
    MR::addVelocity(this, (var_20 * 0.2f) * f30);
    calcBounce(this, nullptr, 100.0f, 0.4f, 40.0f);
    MR::attenuateVelocity(this, 0.992f);
    driftWall();

    if (_104 <= 0) {
        MR::zeroVelocity(this);
        setNerve(GET_NERVE(LeafBoard, LeafBoardNrvWait));
    }
}

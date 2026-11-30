#include "Game/MapObj/LeafBoard.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/WaterInfo.hpp"
#include "Game/Util/ActionSoundUtil.hpp"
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
#include "JSystem/JGeometry/TVec.hpp"

namespace {
    static const f32 sMinMoveFast = 16.0f;
    static const f32 sMinMoveMiddle = 8.0f;
    static const f32 sMinMoveMidHigh = 13.0f;
    static const f32 sMinMoveSlow = 1.0f;
    static const f32 sMinMoveWind = 22.0f;
    static const f32 sMaxPitch = 1.0f;
    static const f32 sMinPitch = 0.1f;
    static const f32 sPitchScale = 1000.0f;
    static const f32 sRotateRate = 0.03f;
};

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
    : LiveActor(pName), mRotateQuat(0.0f, 0.0f, 0.0f, 1.0f), _D0(0.0f, 1.0f, 0.0f), _DC(), _E0(), _E4(), mShadowPos(0.0f, 0.0f, 0.0f),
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

    MR::turnQuatYDirRate(&mRotateQuat, mRotateQuat, _D0, ::sRotateRate);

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

    if (velocityLength <= ::sMinMoveMiddle) {
        MR::startActionSound(this, "Waiting");
    }

    if (velocityLength > ::sMinMoveSlow && velocityLength < 16.0f) {
        f32 linerValue;
        if (velocityLength < ::sMinMoveMidHigh) {
            linerValue = MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveSlow, ::sMinMoveMiddle, 0.1f, 1.0f);
        } else {
            linerValue = MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveMidHigh, 16.0f, 1.0f, 0.0f);
        }

        MR::startActionSound(this, "MoveSlow", ::sPitchScale * linerValue);
    }

    if (velocityLength > ::sMinMoveMiddle) {
        MR::startActionSound(this, "MoveMiddle", ::sPitchScale * MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveMiddle, ::sMinMoveFast, ::sMinPitch, ::sMaxPitch));
    }

    if (velocityLength > ::sMinMoveMidHigh) {
        MR::startActionSound(this, "MoveMidHigh", ::sPitchScale * MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveMidHigh, ::sMinMoveFast, ::sMinPitch, ::sMaxPitch));
    }

    if (velocityLength > ::sMinMoveFast) {
        MR::startActionSound(this, "MoveFast", ::sPitchScale * MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveFast, 27.0f, ::sMinPitch, ::sMaxPitch));
    }

    if (velocityLength > ::sMinMoveWind) {
        MR::startActionSound(this, "MoveWind", ::sPitchScale * MR::getLinerValueFromMinMax(velocityLength, ::sMinMoveWind, 50.0f, ::sMinPitch, ::sMaxPitch));
    }
}

void LeafBoard::driftWall() {
    /*
    r30: this
    r31: "LeafBoard"
    */
    if (MR::isBindedWall(this)) {
        // fn_800124F0(this, -MR::getWallNormal(this));
        // I don't think I'll be able to continue decomping this until fn_800124F0 is figured out.
    }

    // a4
}

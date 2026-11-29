#include "Game/Enemy/HammerBros_UNK1.hpp"
#include "Game/Enemy/HammerBros.hpp"

#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/Player/YoshiLockOnManager.hpp"
#include "Game/Player/YoshiUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MtxUtil.hpp"

HammerBrosProjectile::HammerBrosProjectile(const char* pName)
    : LiveActor(pName), mHolder(), mAnimScaleCtrl(), mFront(0.0f, 0.0f, 1.0f), _A4(0.0f, 0.0f, 0.0f), _B0(), _B4() {
}

void HammerBrosProjectile::init(const JMapInfoIter& rIter) {
    mAnimScaleCtrl = new AnimScaleController(nullptr);
    mYoshiLockOnTarget = MR::createYoshiLockOnTarget(this, getBaseMtx(), TVec3f(0.0f));
}



void HammerBrosProjectile::appear() {
    LiveActor::appear();
    MR::setScale(this, TVec3f(0.0f));
    MR::validateHitSensors(this);
    _A4.z = 0.0f; // TODO: Is ZYX really what Nintendo wrote?
    _A4.y = 0.0f;
    _A4.x = 0.0f;
    _B0 = 0;
    MR::calcGravity(this);
    mHolder = nullptr;
    _B4 = false;
}

void HammerBrosProjectile::control() {
    mAnimScaleCtrl->updateNerve(); // TODO: Probably just update(), but I couldn't get it to inline

    if (!isNerveYoshiEat() && !isNerveYoshiHold() && !isNerveHold()) {
        YoshiFunction::tryYoshiProjectile(mYoshiLockOnTarget);
    }
    MR::calcAndSetBaseTRMtxFromGravityAndZAxis(this, mFront);
    MR::calcFrontVec(&mFront, this);

    if (!_B4) {
        TVec3f vec = TVec3f(0.0f);
        PSMTXMultVecSR(getBaseMtx(), &_A4, &vec);
        MR::setVelocity(this, vec);
    }
    else {
        MR::setVelocity(this, TVec3f(0.0f));
    }
}

void HammerBrosProjectile::calcAndSetBaseMtx() {
    if (mHolder) {
        Mtx mtx;
        PSMTXIdentity(mtx);
        mHolder->getHoldingMtx(mtx);
        MR::setBaseTRMtx(this, mtx);
        MR::extractMtxTrans(mtx, &mPosition);
    }
    MR::calcFrontVec(&mFront, this);
    MR::updateBaseScale(this, mAnimScaleCtrl);
}

void HammerBrosProjectile::startHold(BrosBase* holder) {
    mHolder = holder;
    if (MR::isDead(this)) {
        Mtx mtx;
        PSMTXIdentity(mtx);
        mHolder->getHoldingMtx(mtx);
        MR::setBaseTRMtx(this, mtx);
        MR::extractMtxTrans(mtx, &mPosition);
        MR::calcFrontVec(&mFront, this);
        appear();
        mHolder = holder;
    }

    MR::zeroVelocity(this);
    MR::tryDeleteEffectAll(this);
}

void HammerBrosProjectile::attackSensor(HitSensor* pSender, HitSensor* pReceiver){
    if (isNerveYoshiThrow()) {
        if (!MR::isSensorEnemy(pReceiver) && !MR::isSensorMapObj(pReceiver) && !MR::isSensorNpc(pReceiver))
            return;
        if (!MR::sendArbitraryMsg(8, pReceiver, pSender))
            return;
        _B0 = 4;
        kill();
        return;
    }

    if (MR::isSensorPlayerOrRide(pReceiver)) {
        if (!_B4 && MR::sendMsgEnemyAttack(pReceiver, pSender)) {
            _B0 = 3;
            kill();
            return;
        }
        MR::sendMsgPush(pReceiver, pSender);
        return;
    }

    if (MR::isSensorYoshi(pReceiver)) {
        if (!_B4 && MR::sendMsgPush(pReceiver, pSender)) {
            _B0 = 3;
            kill();
            return;
        }
        return;
    }

    MR::sendMsgEnemyAttack(pReceiver, pSender);
}

bool HammerBrosProjectile::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgPlayerHitAll(msg) || MR::isMsgStarPieceAttack(msg)) {
        _B0 = 2;
        kill();
        kill();
        return true;
    }
    return false;
}

bool HammerBrosProjectile::receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isDead(this)) {
        return false;
    }

    if (MR::isMsgYoshiStartTongue(msg)) {
        return tryStartYoshiEat();
    }

    if (MR::isMsgYoshiLoopTongue(msg)) {
        return true;
    }

    if (MR::isMsgYoshiStartEaten(msg)) {
        return tryStartYoshiHold();
    }

    if (MR::isMsgYoshiReleaseEaten(msg)) {
        return tryStartYoshiThrow();
    }

    if (MR::isMsgYoshiCancelEaten(msg)) {
        _B0 = 4;
        kill();
        kill();
        return true;
    }

    return false;
}


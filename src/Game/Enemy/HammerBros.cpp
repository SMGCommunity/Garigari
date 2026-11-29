#include "Game/Enemy/HammerBros.hpp"

#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/Enemy/HammerBrosHammer.hpp"
#include "Game/Enemy/HammerBros_UNK0.hpp"
#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/LiveActor/ActorJointCtrl.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/MapObj/MapObjConnector.hpp"
#include "Game/Player/YoshiLockOnManager.hpp"
#include "Game/Player/YoshiUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorInitUtil.hpp"
#include "Game/Util/ActorStateUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/RailUtil.hpp"

BrosBase::BrosBase(const char* pName)
    : LiveActor(pName), _A4(), _A8(), mFront(0.0f, 0.0f, 1.0f), mUseClosestPoint(true), mHasStartDelay(), mItemType(1), mActorJointCtrl(), _CC(), mMapObjConnector(), _D4() {
    mYoshiLockOnTarget = MR::createYoshiLockOnTarget(this, nullptr, TVec3f(0.0f));
}

void BrosBase::init(const JMapInfoIter& rIter) {
    mActorJointCtrl = new ActorJointCtrl(this);
    mActorJointCtrl->endFaceCtrl(0);

    mAnimScaleCtrl = new AnimScaleController(nullptr);
    mAnimScaleCtrl->setParamTight();

    // TODO: Unknown function call here

    bool arg3 = false;
    MR::getJMapInfoArg3WithInit(rIter, &arg3);
    if (arg3) {
        mMapObjConnector = new MapObjConnector(this);
    }
}

void BrosBase::getHoldingMtx(MtxPtr mtxout) {
    MtxPtr jointmtx = MR::getJointMtx(this, "HandR");
    Mtx mtx;
    PSMTXIdentity(mtx);
    MR::makeMtxTR(mtx, getHoldPosition(), getHoldRotation());
    PSMTXConcat(jointmtx, mtx, mtxout);
}



void BrosBase::startFaceCtrl() {
    mActorJointCtrl->startFaceCtrl(10);
}

void BrosBase::endFaceCtrl() {
    mActorJointCtrl->endFaceCtrl(10);
}

void BrosBase::calcAndSetBaseMtx() {
    mActorJointCtrl->setCallBackFunction();
    MR::calcAndSetBaseTRMtxFromGravityAndZAxis(this, mFront);
    MR::updateBaseScale(this, mAnimScaleCtrl);
    if (mMapObjConnector != nullptr && _D4) {
        mMapObjConnector->connect();
    }
}

void BrosBase::initItem(const JMapInfoIter& rIter) {
    MR::getJMapInfoArg1NoInit(rIter, &mItemType);
    if (mItemType) {
        // TODO: missing function here
    }

    MR::declareStarPiece(this, 9);
    MR::declareCoin(this, 3);
}
void BrosBase::appearStarPiece() {
    if (mItemType) {
        MR::appearStarPiece(this, mPosition, 3, 10.0f, 40.0f, false);
    }
}

void BrosBase::appearCoin() {
    if (mItemType) {
        MR::appearCoinPop(this, mPosition, 1);
    }
}




namespace NrvHammerBros {
    NEW_NERVE(HammerBrosNrvAppear, HammerBros, Appear);
    NEW_NERVE(HammerBrosNrvWait, HammerBros, Wait);
    NEW_NERVE(HammerBrosNrvJump, HammerBros, Jump);
    NEW_NERVE(HammerBrosNrvAttack, HammerBros, Attack);
    NEW_NERVE(HammerBrosNrvSwoon, HammerBros, Swoon);
    NEW_NERVE(HammerBrosNrvBlowDown, HammerBros, BlowDown);
    NEW_NERVE(HammerBrosNrvSwoonPressDown, HammerBros, SwoonPressDown);
    NEW_NERVE(HammerBrosNrvStandPressDown, HammerBros, StandPressDown);
    NEW_NERVE(HammerBrosNrvGuard, HammerBros, Guard);
    NEW_NERVE(HammerBrosNrvSupportFreezeStand, HammerBros, SupportFreezeStand);
    NEW_NERVE(HammerBrosNrvSupportFreezeSwoon, HammerBros, SupportFreezeSwoon);
}



HammerBros::HammerBros(const char* pName) : BrosBase(pName), _E0(), mStartDelay(), mStateJump(), mStateAttack(), mStateSwoon() {
    _E8.identity();
}

void HammerBros::init(const JMapInfoIter& rIter) {
    MR::initActor(this, rIter, "HammerBros", false);
    BrosBase::init(rIter);

    for (s32 i = 0; i < BROSBASE_MAX_PROJECTILES; i++) {
        mProjectiles[i] = new HammerBrosHammer("ハンマー");
        mProjectiles[i]->initWithoutIter();
    }

    if (MR::isExistRail(this)) {
        MR::moveCoordToRailPoint(this, MR::getRailPointNum(this)-1);
    }

    MR::calcFrontVec(&mFront, this);
    MR::getJMapInfoArg0NoInit(rIter, &mStartDelay);
    if (mStartDelay > 0) {
        mHasStartDelay = true;
    }
    bool arg2 = false;
    MR::getJMapInfoArg2NoInit(rIter, &arg2);
    if (arg2)
        mUseClosestPoint = false;

    initState();

    initItem(rIter);

    MR::useStageSwitchSyncAppear(this, rIter);

    mSupportFreezeStand = new WalkerStateBindStarPointer(this, mAnimScaleCtrl);
    MR::initActorState(this, mSupportFreezeStand, GET_NERVE(HammerBros, HammerBrosNrvSupportFreezeStand), "SupportFreezeStand");

    mSupportFreezeSwoon = new WalkerStateBindStarPointer(this, mAnimScaleCtrl);
    MR::initActorState(this, mSupportFreezeSwoon, GET_NERVE(HammerBros, HammerBrosNrvSupportFreezeSwoon), "SupportFreezeSwoon");

    MR::validateClipping(this);
}



void HammerBros::initState() {
    initNerve(GET_NERVE(HammerBros, HammerBrosNrvAppear), 16);
    mStateJump = new HammerBrosStateJump(this);
    mStateAttack = new HammerBrosStateAttack(this);
    mStateSwoon = new HammerBrosStateSwoon(this);
    MR::initActorState(this, mStateJump, GET_NERVE(HammerBros, HammerBrosNrvJump), "Jump");
    MR::initActorState(this, mStateAttack, GET_NERVE(HammerBros, HammerBrosNrvAttack), "Attack");
    MR::initActorState(this, mStateSwoon, GET_NERVE(HammerBros, HammerBrosNrvSwoon), "Swoon");
}
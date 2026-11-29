#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

#define BROSBASE_MAX_PROJECTILES 5

class HammerBrosProjectile;
class AnimScaleController;
class ActorJointCtrl;
class YoshiLockOnTarget;
class MapObjConnector;
class WalkerStateBindStarPointer;
class HammerBrosStateJump;
class HammerBrosStateAttack;
class HammerBrosStateSwoon;

class BrosBase : public LiveActor {
public:
    BrosBase(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void calcAndSetBaseMtx();

    virtual TVec3f& getHoldPosition() = 0;
    virtual TVec3f& getHoldRotation() = 0;
    virtual void throwProjectile(HammerBrosProjectile*) = 0;

    void getHoldingMtx(MtxPtr);
    void startFaceCtrl();
    void endFaceCtrl();
    void initItem(const JMapInfoIter&);
    void appearStarPiece();
    void appearCoin();
    bool isStand();
    bool isAllowYoshiEat();
    void updateProjectile();

    HammerBrosProjectile* mProjectiles[BROSBASE_MAX_PROJECTILES];  //_90, _94, _98, _9C, _A0
    s32 _A4;                                                     //_A4
    s32 _A8;                                                     //_A8
    TVec3f mFront;                                               //_AC
    bool mUseClosestPoint;                                       //_B8
    bool mHasStartDelay;                                         //_B9
    s32 mItemType;                                               //_BC
    AnimScaleController* mAnimScaleCtrl;                         //_C0
    ActorJointCtrl* mActorJointCtrl;                             //_C4
    YoshiLockOnTarget* mYoshiLockOnTarget;                       //_C8
    s32 _CC;                                                     //_CC
    MapObjConnector* mMapObjConnector;                           //_D0
    bool _D4;                                                    //_D4
    WalkerStateBindStarPointer* mSupportFreezeStand;             //_D8
    WalkerStateBindStarPointer* mSupportFreezeSwoon;             //_DC
};



class HammerBros : public BrosBase {
public:
    HammerBros(const char*);

    virtual void init(const JMapInfoIter&);

    void initState();

    void exeAppear();
    void exeWait();
    void exeJump();
    void exeAttack();
    void exeSwoon();
    void exeBlowDown();
    void exeSwoonPressDown();
    void exeStandPressDown();
    void exeGuard();
    void exeSupportFreezeStand();
    void exeSupportFreezeSwoon();
    
	f32 _E0;                           //_E0
    s32 mStartDelay;                   //_E4
    TPos3f _E8;                       //_E8
    HammerBrosStateJump* mStateJump;   //_118
    HammerBrosStateAttack* mStateAttack;  //_11C
    HammerBrosStateSwoon* mStateSwoon;   //_120
};
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "JSystem/JGeometry/TMatrix.hpp"
#include "JSystem/JGeometry/TVec.hpp"

class LeafBoard : public LiveActor {
public:
    /// @brief Creates a new `LeafBoard` instance.
    /// @pName A pointer to the null-terminated name of the object.
    LeafBoard(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void initAfterPlacement();
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual void attackSensor(HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveMsgPush(HitSensor* pSender, HitSensor* pReceiver);
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);

    void updateShadow();
    void startSound();
    void driftWall();

    void exeWait();
    void exePlayerOn();
    void exeMove();

    /* 0x090 */ TPos3f mMtx;
    /* 0x0C0 */ TQuat4f mRotateQuat;
    /* 0x0D0 */ TVec3f _D0;
    /* 0x0DC */ f32 _DC;
    /* 0x0E0 */ f32 _E0;
    /* 0x0E4 */ f32 _E4;
    /* 0x0E8 */ TVec3f mShadowPos;
    /* 0x0F4 */ TVec3f mShadowNormal;
    /* 0x100 */ f32 mShadowAlpha;
    /* 0x104 */ s32 _104;
    /* 0x108 */ bool _108;
};

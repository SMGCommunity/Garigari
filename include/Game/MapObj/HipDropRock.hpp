#pragma once

#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class HipDropRock : public LiveActor {
public:
    HipDropRock(const char* pName);

    virtual void init(const JMapInfoIter&);
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void initBreakModel();
    void initItem(const JMapInfoIter&);
    void appearItem();

    void exeWait();
    void exeBreak();
    void exeWreck();

    /* 0x90 */ ModelObj* mBreakModel;
    /* 0x94 */ TMtx34f mBreakModelMtx;
    /* 0xC4 */ s32 mItemType;
    /* 0xC8 */ s32 mStarPieceNum;
    /* 0xCC */ bool mHideRemains;
};

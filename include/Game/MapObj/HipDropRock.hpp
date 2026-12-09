#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "JSystem/JGeometry/TMatrix.hpp"

class HipDropRock : public LiveActor {
public:
    HipDropRock(const char* pName);
    void init(const JMapInfoIter&);
    bool receiveMsgPlayerAttack(unsigned long, HitSensor*, HitSensor*);
    bool receiveOtherMsg(unsigned long, HitSensor*, HitSensor*);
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

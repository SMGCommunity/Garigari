#include "Game/MapObj/ExterminationSwitch.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <decomp.h>

namespace NrvExterminationSwitch {
    NEW_NERVE(ExterminationSwitchNrvAppear, ExterminationSwitch, Appear);
    NEW_NERVE(ExterminationSwitchNrvWatching, ExterminationSwitch, Watching);
    NEW_NERVE(ExterminationSwitchNrvAppearStar, ExterminationSwitch, AppearStar);
    NEW_NERVE(ExterminationSwitchNrvSwitchOn, ExterminationSwitch, SwitchOn);
};

namespace MR {
    EXTERN_UNKNOWN_FUNC(void, 8005A310, s32);
};  // namespace MR

ExterminationSwitch::ExterminationSwitch(const char* pName) : LiveActor(pName), _94(), mActivationDelay(), mShowCounter() {
    if (MR::isEqualString(pName, "全滅監視チェッカー[パワースター]")) {
        _94 = 1;
    }
}

void ExterminationSwitch::init(const JMapInfoIter &rIter) {
    MR::connectToSceneMapObjMovement(this);

    s32 childObjNum = MR::getChildObjNum(rIter);

    mObjects = new LiveActorGroup("全滅アクター", childObjNum);

    for (s32 i = 0; i < childObjNum; i++) {
        mObjects->registerActor(static_cast<LiveActor*>(NameObjFactory::initChildObj(rIter, i)));
    }

    MR::invalidateClipping(this);

    MR::useStageSwitchAwake(this, rIter);

    s32 arg0 = -1;
    MR::getJMapInfoArg0NoInit(rIter, &arg0);

    MR::getJMapInfoArg1NoInit(rIter, &mActivationDelay);

    if (_94 == 1) {
        mShowCounter = true;
        mActivationDelay = 105;

        bool arg2 = false;
        MR::getJMapInfoArg2NoInit(rIter, &arg2);

        if (arg2) {
            mShowCounter = false;
        }

        MR::declarePowerStar(this, arg0);
    } else if (_94 == 0) {
        MR::initUseStageSwitchWriteA(this, rIter);
    }

    if (mShowCounter) {
        MR::createDestroyCounter(mObjects->mObjectCount);
        MR::validateDestroyCounter();
    }

    initSound(2, "ExterminationGeneralChecker");

    initNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvAppear));

    MR::useStageSwitchSyncAppear(this, rIter);
}

void ExterminationSwitch::exeWatching() {
    if (MR::isStep(this, 60)) {
        for (s32 i = 0; i < mObjects->mObjectCount; i++) {
            MR::isDead(mObjects->getActor(i));
        }
    }

    /*
    r29: this
    r30: i
    r31: numDeadObjects
    */

    s32 numDestroyedObjects = 0;

    for (s32 i = 0; i < mObjects->mObjectCount; i++) {
        if (MR::isDead(mObjects->getActor(i))) {
            numDestroyedObjects++;
        }
    }

    if (mShowCounter) {
        MR::fn_8005A310(mObjects->mObjectCount - numDestroyedObjects);
    }
}

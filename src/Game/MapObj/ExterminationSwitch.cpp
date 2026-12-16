#include "Game/MapObj/ExterminationSwitch.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include "Game/Util/ActionSoundUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/StringUtil.hpp"

namespace NrvExterminationSwitch {
    NEW_NERVE(ExterminationSwitchNrvAppear, ExterminationSwitch, Appear);
    NEW_NERVE(ExterminationSwitchNrvWatching, ExterminationSwitch, Watching);
    NEW_NERVE(ExterminationSwitchNrvAppearStar, ExterminationSwitch, AppearStar);
    NEW_NERVE(ExterminationSwitchNrvSwitchOn, ExterminationSwitch, SwitchOn);
};  // namespace NrvExterminationSwitch

ExterminationSwitch::ExterminationSwitch(const char* pName) : LiveActor(pName), mOnActivate(), mActivationDelay(), mShowCounter() {
    if (MR::isEqualString(pName, "全滅監視チェッカー[パワースター]")) {
        mOnActivate = OnActivate_AppearPowerStar;
    }
}

void ExterminationSwitch::init(const JMapInfoIter& rIter) {
    MR::connectToSceneMapObjMovement(this);

    s32 childObjNum = MR::getChildObjNum(rIter);

    mObjects = new LiveActorGroup("全滅アクター", childObjNum);

    for (s32 i = 0; i < childObjNum; i++) {
        mObjects->registerActor(static_cast< LiveActor* >(NameObjFactory::initChildObj(rIter, i)));
    }

    MR::invalidateClipping(this);

    MR::useStageSwitchAwake(this, rIter);

    s32 arg0 = -1;
    MR::getJMapInfoArg0NoInit(rIter, &arg0);

    MR::getJMapInfoArg1NoInit(rIter, &mActivationDelay);

    if (mOnActivate == OnActivate_AppearPowerStar) {
        mShowCounter = true;
        mActivationDelay = 105;

        bool arg2 = false;
        MR::getJMapInfoArg2NoInit(rIter, &arg2);

        if (arg2) {
            mShowCounter = false;
        }

        MR::declarePowerStar(this, arg0);
    } else if (mOnActivate == OnActivate_OnSwitchA) {
        MR::initUseStageSwitchWriteA(this, rIter);
    }

    if (mShowCounter) {
        MR::createDestroyCounter(getObjectCount());
        MR::validateDestroyCounter();
    }

    initSound(2, "ExterminationGeneralChecker");

    initNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvAppear));

    MR::useStageSwitchSyncAppear(this, rIter);
}

void ExterminationSwitch::exeWatching() {
    if (MR::isStep(this, 60)) {
        for (s32 i = 0; i < getObjectCount(); i++) {
            MR::isDead(mObjects->getActor(i));
        }
    }

    s32 numObjectsRemaining = 0;

    for (s32 i = 0; i < getObjectCount(); i++) {
        if (!MR::isDead(mObjects->getActor(i))) {
            numObjectsRemaining++;
        }
    }

    if (mShowCounter) {
        MR::fn_8005A310(getObjectCount() - numObjectsRemaining);
    }

    if (numObjectsRemaining > 0) {
        return;
    }

    if (mOnActivate == OnActivate_AppearPowerStar) {
        if (!MR::isPlayerDead()) {
            MR::startActionSound(this, "CompleteInstant");
        }

        MR::fn_80024F50();
        setNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvAppearStar));
    } else if (mOnActivate == OnActivate_OnSwitchA) {
        setNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvSwitchOn));
    }
}

void ExterminationSwitch::exeAppear() {
    if (MR::isFirstStep(this)) {
        for (s32 i = 0; i < getObjectCount(); i++) {
            MR::isDead(mObjects->getActor(i));
        }
    }

    setNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvWatching));
}

void ExterminationSwitch::exeAppearStar() {
    if (MR::isGreaterEqualStep(this, mActivationDelay)) {
        MR::requestAppearPowerStar(this);
        kill();
    }
}

void ExterminationSwitch::exeSwitchOn() {
    if (MR::isValidSwitchA(this) && MR::isGreaterEqualStep(this, mActivationDelay)) {
        MR::onSwitchA(this);
        kill();
    }
}

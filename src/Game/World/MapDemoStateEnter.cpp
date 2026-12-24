#include "Game/World/MapDemoStateEnter.hpp"
#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include <decomp.h>

EXTERN_UNKNOWN_FUNC(void, 804E1590, GrandGalaxyMap*, const char*)
EXTERN_UNKNOWN_FUNC(void, 804E1740, GrandGalaxyMap*, s32, s32)

namespace NrvMapStateDemo {
    NEW_NERVE(MapDemoStateEnterNrvWait, MapDemoStateEnter, Wait);
    NEW_NERVE(MapDemoStateEnterNrvZoom, MapDemoStateEnter, Zoom);
};  // namespace NrvMapStateDemo

MapDemoStateEnter::MapDemoStateEnter(GrandGalaxyMap* pHost) : ActorStateBase< GrandGalaxyMap >("State[開始デモ]", pHost) {
}

void MapDemoStateEnter::init() {
    initNerve(GET_NERVE(MapStateDemo, MapDemoStateEnterNrvWait));
    mIsDead = true;
}

void MapDemoStateEnter::appear() {
    mIsDead = false;
    fn_804E1590(getHost(), "Wait");
    fn_804E1740(getHost(), -1, 0);

    MR::openSystemWipeWhiteFade();

    setNerve(GET_NERVE(MapStateDemo, MapDemoStateEnterNrvZoom));
}

void MapDemoStateEnter::kill() {
    fn_804E1740(getHost(), -1, -1);
    mIsDead = true;
}

void MapDemoStateEnter::exeZoom() {
    if (MR::isFirstStep(this)) {
        mFovy = MR::getFovy();
    }

    // FIXME: float shenanigans, possibly calcNerveRate inline
    MR::setFovy(MR::getEaseOutValue(static_cast< f32 >(getNerveStep()) / 20.0f, 0.01f, mFovy, 1.0f));

    if (MR::isStep(this, 20)) {
        kill();
    }
}

void MapDemoStateEnter::exeWait() {
    mFovy = MR::getFovy();

    setNerve(GET_NERVE(MapStateDemo, MapDemoStateEnterNrvZoom));
}

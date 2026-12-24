#include "Game/Enemy/HammerBros_UNK0.hpp"

#include "Game/Enemy/HammerBros.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorAnimUtil.hpp"
#include "Game/Util/GravityUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"

namespace {
    static s32 sStateJumpStepA = 8; // TODO: Needs a better name
    static s32 sStateJumpStepB = 6; // TODO: Needs a better name
    static s32 sStateJumpStepC = 48; // TODO: Needs a better name
}

namespace NrvHammerBrosStateJump {
    NEW_NERVE(HammerBrosStateJumpNrvJumpStart, HammerBrosStateJump, JumpStart);
    NEW_NERVE(HammerBrosStateJumpNrvJump, HammerBrosStateJump, Jump);
    NEW_NERVE(HammerBrosStateJumpNrvJumpEnd, HammerBrosStateJump, JumpEnd);
}

HammerBrosStateJump::HammerBrosStateJump(BrosBase* pOwner)
    : ActorStateBase< BrosBase >("State[ジャャンプ]", pOwner), _10(), _14(),
      _18(0.0f, 0.0f, 0.0f),
      _24(0.0f, 0.0f, 0.0f),
      _30(0.0f, 0.0f, 0.0f),
      _3C(0.0f, 0.0f, 0.0f),
      _48(0.0f, 0.0f, 0.0f) {
}

void HammerBrosStateJump::init() {
    initNerve(GET_NERVE(HammerBrosStateJump, HammerBrosStateJumpNrvJumpStart));
    _18 = getHost()->mPosition;
    kill();
}

void HammerBrosStateJump::appear() {
    ActorStateBase< BrosBase >::appear();
    getHost()->startFaceCtrl();
    setNerve(GET_NERVE(HammerBrosStateJump, HammerBrosStateJumpNrvJumpStart));
    _3C = TVec3f(0.0f, 0.0f, 1.0f);
    _48 = TVec3f(0.0f);
}

void HammerBrosStateJump::exeJumpStart() {
    if (MR::isFirstStep(this)) {
        MR::startAction(getHost(), "JumpStart");
    }
    if (MR::isStep(this, sStateJumpStepA) && getHost()->mHasStartDelay) {
        // TODO: Unknown function call
    }
    if (MR::isStep(this, sStateJumpStepB)) {
        _54 = 0;
        // Unknown function call
        TVec3f grav(0.0f);
        TVec3f grav2(0.0f);
        MR::calcGravityVector(getHost(), _24, &grav, nullptr, 0);
        MR::calcGravityVector(getHost(), _30, &grav2, nullptr, 0);
        TVec3f map(0.0f);
        if (!MR::getFirstPolyOnLineToMap(&map, nullptr, grav * 1000.0f, grav * 500.0f)) {
            map = _24;
        }
        TVec3f map2(0.0f);
        if (!MR::getFirstPolyOnLineToMap(&map, nullptr, grav2 * 1000.0f, grav2 * 500.0f)) {
            map2 = _30;
        }

        if (MR::isSameDirection(grav, grav2)) {
            // TODO: A lot of Math
        } else {
            // TODO: A lot of math
        }
    }
    if (MR::isGreaterEqualStep(this, sStateJumpStepB)) {
        // TODO: Unknown function call
        if (_54 >= sStateJumpStepC - 1) {
            setNerve(GET_NERVE(HammerBrosStateJump, HammerBrosStateJumpNrvJumpEnd));
            return;
        }
    }

    if (MR::isActionEnd(getHost())) {
        setNerve(GET_NERVE(HammerBrosStateJump, HammerBrosStateJumpNrvJump));
    }
}







HammerBrosStateAttack::HammerBrosStateAttack(BrosBase* pOwner) : ActorStateBase< BrosBase >("State[攻撃]", pOwner), _10() {

}








HammerBrosStateSwoon::HammerBrosStateSwoon(BrosBase* pOwner) : ActorStateBase< BrosBase >("State[ひるみ]", pOwner), _10(), _14() {

}
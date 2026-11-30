#pragma once

#include "Game/LiveActor/ActorStateBase.hpp"
#include <JSystem/JGeometry/TVec.hpp>

class BrosBase;

class HammerBrosStateJump : public ActorStateBase< BrosBase > {
public:
    HammerBrosStateJump(BrosBase*);

    virtual void init();
    virtual void appear();

    void exeJumpStart();
    void exeJump();
    void exeJumpEnd();


    s32 _10;     //_10
    s32 _14;     //_14
    TVec3f _18;  //_18
    TVec3f _24;  //_24
    TVec3f _30;  //_30
    TVec3f _3C;  //_3C
    TVec3f _48;  //_48
    s32 _54;     //_54
};

class HammerBrosStateAttack : public ActorStateBase< BrosBase > {
public:
    HammerBrosStateAttack(BrosBase*);

    virtual void init();
    virtual void appear();

    s32 _10;  //_10
};

class HammerBrosStateSwoon : public ActorStateBase< BrosBase > {
public:
    HammerBrosStateSwoon(BrosBase*);

    virtual void init();
    virtual void appear();

    s32 _10;  //_10
    bool _14; // 0x14
};
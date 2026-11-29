#pragma once

#include "Game/Enemy/HammerBros_UNK1.hpp"

class WalkerStateBindStarPointer;

class HammerBrosHammer : public HammerBrosProjectile {
public:
    HammerBrosHammer(const char*);

    virtual void init(const JMapInfoIter&);
    virtual void appear();
    virtual void kill();
    virtual void control();

    virtual void appear(const TVec3f*, const TVec3f*);
    virtual bool isNerveHold();
    virtual bool isNerveYoshiEat();
    virtual bool isNerveYoshiHold();
    virtual bool isNerveYoshiThrow();
    virtual bool tryStartYoshiEat();
    virtual bool tryStartYoshiHold();
    virtual bool tryStartYoshiThrow();

    void exeWait();
    void exeSpin();
    void exeYoshiTongue();
    void exeYoshiEaten();
    void exeYoshiShot();
    void exeSupportFreeze();

    WalkerStateBindStarPointer* mSupportFreeze;
};
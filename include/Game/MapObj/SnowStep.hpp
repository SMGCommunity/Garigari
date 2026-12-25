#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "JSystem/JGeometry/TMatrix.hpp"
#include "JSystem/JGeometry/TVec.hpp"
#include "revolution/types.h"

class SnowStep : public LiveActor {
public:
    SnowStep(const char*);

    void init(const JMapInfoIter&);
    void appearSnowStep(const TVec3f&, const TVec3f&, s32, s32, s32, f32);
    void control();
    void calcAndSetBaseMtx();
    u32 getSensorType();

    void exeExtend();
    void exeWait();
    void exeShrink();

    /* 0x90 */ TMtx34f mCollisionMtx;
    /* 0xC0 */ TQuat4f mRotateQuat;
    /* 0xD0 */ s32 mExtendStep;
    /* 0xD4 */ s32 mWaitStep;
    /* 0xD8 */ s32 mShrinkStep;
    /* 0xDC */ f32 mTargetScale;
    /* 0xE0 */ f32 mCollisionScale;
};

class SnowStepHolder : public DeriveActorGroup< SnowStep > {
public:
    SnowStepHolder();
};

namespace MR {
    void createSnowStepHolder();
    bool appearSnowStep(TVec3f&, TVec3f&, s32, s32, s32, f32);
}  // namespace MR

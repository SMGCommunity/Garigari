#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <JSystem/JUtility/JUTVideo.hpp>
#include <revolution/types.h>

struct ResTIMG;

namespace MR {
    s32 getScreenWidth();
    inline s32 getScreenHeight() NO_INLINE {
        return JUTVideo::getManager()->getEfbHeight();
    }
    s32 getFrameBufferWidth() NO_INLINE;
    inline s32 getFrameBufferHeight() NO_INLINE {
        return JUTVideo::getManager()->getEfbHeight();
    }
    const ResTIMG* getScreenResTIMG();

    void openSystemWipeWhiteFade(s32 frame = -1);
    void deactivateDefaultGameLayout();
    void createDestroyCounter(s32);
    void validateDestroyCounter();
    void fn_8005A310(s32);
};  // namespace MR

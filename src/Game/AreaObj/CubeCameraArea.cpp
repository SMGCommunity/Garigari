#include "Game/AreaObj/CubeCameraArea.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include <revolution/types.h>

#include <cstring>

CubeCameraArea::CubeCameraArea(const char* pName) : AreaObj(pName), mZoneID(), _48() {
}

// needed to get sCubeCategory emitted in sbss;
s32 CubeCameraArea::sCubeCategory = 0;

void CubeCameraArea::init(const JMapInfoIter& rIter) {
    AreaObj::init(rIter);

    const char* valid;

    if (rIter.getValue("Validity", &valid)) {
        if (strcmp(valid, "Invalid") == 0) {
            mIsValid = false;
        }
    }

    if (isValidSwitchA()) {
        mIsValid = false;
    }

    if (rIter.isValid()) {
        mZoneID = MR::getPlacedZoneId(rIter);
    } else {
        mZoneID = 0;
    }

    _48 = getCategoryArg();
    if (getCategoryArg() < 0) {
        _48 = 1;
    }
    if (_48 == 0) {
        _48 = 1;
    }

    MR::connectToSceneAreaObj(this);
}

void CubeCameraArea::movement() {
    if (!isValid()) {
        if (isValidSwitchA() && isOnSwitchA()) {
            mIsValid = true;
        }
    } else if (isValidSwitchB() && isOnSwitchB()) {
        mIsValid = false;
    }
}

s32 CubeCameraArea::getAreaPriority() const {
    return mObjArg2;
}

bool CubeCameraArea::isValidCameraID() const {
    return mObjArg0 >= 0;
}

u16 CubeCameraArea::getCameraID() const {
    return mObjArg0;
}

bool CubeCameraArea::isInVolume(const TVec3f& rVec) const {
    return (_48 & sCubeCategory) != 0 && AreaObj::isInVolume(rVec);
}

void CubeCameraArea::setCurrentCategory(s32 category) {
    sCubeCategory = 1 << category;
}

s32 CubeCameraArea::getCategoryArg() const {
    return mObjArg3;
}

CubeCameraMgr::CubeCameraMgr(s32 maxNum, const char* pName) : AreaObjMgr(maxNum, pName) {
    CubeCameraArea::sCubeCategory = 1;
}

void CubeCameraMgr::initAfterLoad() {}


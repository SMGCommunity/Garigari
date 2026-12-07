#include "Game/Map/WaterInfo.hpp"

WaterInfo::WaterInfo() {
    clear();
}

bool WaterInfo::isInWater() const {
    if (mWaterArea != nullptr || mOceanBowl != nullptr || mOceanRing != nullptr || mOceanSphere != nullptr || mWaterStream != nullptr) {
        return true;
    }

    return false;
}

void WaterInfo::clear() {
    mCamWaterDepth = 0.0f;
    _4 = 0.0f;

    mSurfacePos.zero();
    
    mSurfaceNormal.set(0.0f, 1.0f, 0.0f);

    mWaveHeight = 0.0f;

    mStreamVec.zero();

    mEdgeDistance = -1.0f;
    
    mEdgePos.zero();

    mWaterArea = nullptr;
    mOceanBowl = nullptr;
    mOceanRing = nullptr;
    mOceanSphere = nullptr;
    mWaterStream = nullptr;
}

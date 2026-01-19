// StageExports.cpp
#include "StageClass.h"
#include "StageExports.h"

extern "C" {

STAGE_API void* CreateStage() {
    return new Stage();
}

STAGE_API void DisposeStage(void* stage) {
    delete static_cast<Stage*>(stage);
}

STAGE_API void ConnectStage(void* stage) {
    static_cast<Stage*>(stage)->ConnectStage();
}

STAGE_API void MoveXYtoAbsolute(void* stage, double XPos, double YPos) {
    static_cast<Stage*>(stage)->MoveXYtoAbsolute(XPos, YPos);
}

STAGE_API void MoveXYRelative(void* stage, double XPos, double YPos) {
    static_cast<Stage*>(stage)->MoveXYRelative(XPos, YPos);
}

STAGE_API void MoveZtoAbsolute(void* stage, double ZPos) {
    static_cast<Stage*>(stage)->MoveZtoAbsolute(ZPos);
}

STAGE_API double GetZPositionCurrent(void* stage) {
    return static_cast<Stage*>(stage)->GetZPositionCurrent();
}

STAGE_API void GetPositionCurrent(void* stage, double* x, double* y) {
    auto pos = static_cast<Stage*>(stage)->GetPositionCurrent();
    *x = pos.first;
    *y = pos.second;
}
}
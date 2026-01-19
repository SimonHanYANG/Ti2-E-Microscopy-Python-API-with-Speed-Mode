// StageExports.h
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define STAGE_API __declspec(dllexport)


	STAGE_API void* CreateStage();
	STAGE_API void DisposeStage(void* stage);
	STAGE_API void ConnectStage(void* stage);
	STAGE_API void MoveXYtoAbsolute(void* stage, double XPos, double YPos);
	STAGE_API void MoveXYRelative(void* stage, double XPos, double YPos);
	STAGE_API void MoveZtoAbsolute(void* stage, double ZPos);
	STAGE_API double GetZPositionCurrent(void* stage);
	STAGE_API void GetPositionCurrent(void* stage, double* x, double* y);

#ifdef __cplusplus
}
#endif#pragma once

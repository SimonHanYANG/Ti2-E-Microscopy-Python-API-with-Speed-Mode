#include "StageClass.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <cmath>

Stage Ti2EStage;

// 原有函数
extern "C" _declspec(dllexport) void ConnectStage() {
	Ti2EStage.ConnectStage();
}

extern "C" _declspec(dllexport) void MoveXYtoAbsolute(double XPos, double YPos) {
	Ti2EStage.MoveXYtoAbsolute(XPos, YPos);
}

extern "C" _declspec(dllexport) void MoveZtoAbsolute(double ZPos) {
	Ti2EStage.MoveZtoAbsolute(ZPos);
}

extern "C" _declspec(dllexport) void MoveXYRelative(double dXPos, double dYPos) {
	Ti2EStage.MoveXYRelative(dXPos, dYPos);
}

extern "C" _declspec(dllexport) double GetZPositionCurrent() {
	return Ti2EStage.GetZPositionCurrent();
}

// 新增：带速度参数的移动函数
extern "C" _declspec(dllexport) void MoveXYtoAbsoluteWithSpeed(double XPos, double YPos, int XSpeed, int YSpeed) {
	Ti2EStage.MoveXYtoAbsoluteWithSpeed(XPos, YPos, XSpeed, YSpeed);
}

extern "C" _declspec(dllexport) void MoveZtoAbsoluteWithSpeed(double ZPos, int ZSpeed) {
	Ti2EStage.MoveZtoAbsoluteWithSpeed(ZPos, ZSpeed);
}

extern "C" _declspec(dllexport) void MoveXYRelativeWithSpeed(double dXPos, double dYPos, int XSpeed, int YSpeed) {
	Ti2EStage.MoveXYRelativeWithSpeed(dXPos, dYPos, XSpeed, YSpeed);
}

// 新增：速度设置函数
extern "C" _declspec(dllexport) void SetDefaultXYSpeed(int speed) {
	Ti2EStage.SetDefaultXYSpeed(speed);
}

extern "C" _declspec(dllexport) void SetDefaultZSpeed(int speed) {
	Ti2EStage.SetDefaultZSpeed(speed);
}

extern "C" _declspec(dllexport) int GetDefaultXYSpeed() {
	return Ti2EStage.GetDefaultXYSpeed();
}

extern "C" _declspec(dllexport) int GetDefaultZSpeed() {
	return Ti2EStage.GetDefaultZSpeed();
}

// 新增：获取XY当前位置（分别返回X和Y）
extern "C" _declspec(dllexport) void GetPositionCurrent(double* XPos, double* YPos) {
	auto pos = Ti2EStage.GetPositionCurrent();
	*XPos = pos.first;
	*YPos = pos.second;
}
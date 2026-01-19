// StageClass.h
#ifndef _PRIOR_SCIENTIFIC_STAGE_HPP
#define _PRIOR_SCIENTIFIC_STAGE_HPP

#define STAGE_CLASS_API __declspec(dllexport)

#include <iostream>
#include "new_mic_sdk2.h"
#include "new_mic_sdk2_DedicatedCommand.h"

class STAGE_CLASS_API Stage {
public:
    Stage();
    void ConnectStage();
    void MoveXYtoAbsolute(double XPos, double YPos);
    void MoveXYRelative(double XPos, double YPos);
    void MoveZtoAbsolute(double ZPos);
    double GetZPositionCurrent();
    std::pair<double, double> GetPositionCurrent();

    // 新增：按速度移动的API
    void MoveXYtoAbsoluteWithSpeed(double XPos, double YPos, int XSpeed, int YSpeed);
    void MoveZtoAbsoluteWithSpeed(double ZPos, int ZSpeed);
    void MoveXYRelativeWithSpeed(double dXPos, double dYPos, int XSpeed, int YSpeed);

    // 新增：设置默认速度
    void SetDefaultXYSpeed(int speed);
    void SetDefaultZSpeed(int speed);
    int GetDefaultXYSpeed();
    int GetDefaultZSpeed();

protected:
    int m_defaultXYSpeed = 9;  // 默认XY速度
    int m_defaultZSpeed = 9;   // 默认Z速度
};

#endif
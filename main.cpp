#include "StageClass.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <cmath>

// 坐标限幅函数
double clamp(double value, double min, double max) {
    return std::fmin(std::fmax(value, min), max);
}

// Z轴上下移动函数（带速度参数）
void moveZUpDown(Stage& stage, double baseZPos, double delta = 500.0, int speed = 9) {
    std::cout << "  [Z轴] 向上移动 " << delta << " um (速度=" << speed << ")\n";
    stage.MoveZtoAbsoluteWithSpeed(baseZPos + delta, speed);
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    std::cout << "  [Z轴] 返回基准位置 (速度=" << speed << ")\n";
    stage.MoveZtoAbsoluteWithSpeed(baseZPos, speed);
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
}

// 测试不同速度的移动
void testSpeedModes(Stage& stage) {
    std::cout << "\n========================================\n";
    std::cout << "  速度模式测试\n";
    std::cout << "========================================\n\n";

    // 速度说明
    std::cout << "XY轴速度对照表:\n";
    std::cout << "  1: 25.00 mm/s   2: 22.00 mm/s   3: 17.00 mm/s\n";
    std::cout << "  4: 12.00 mm/s   5:  5.00 mm/s   6:  2.50 mm/s\n";
    std::cout << "  7:  1.00 mm/s   8:  0.50 mm/s   9:  0.25 mm/s\n\n";

    std::cout << "Z轴速度对照表:\n";
    std::cout << "  1:  2.50 mm/s   2:  2.25 mm/s   3:  2.00 mm/s\n";
    std::cout << "  4:  1.70 mm/s   5:  1.50 mm/s   6:  1.25 mm/s\n";
    std::cout << "  7:  1.00 mm/s   8:  0.75 mm/s   9:  0.50 mm/s\n\n";

    // 测试1: 快速移动 (速度1)
    std::cout << "【测试1】快速移动到 (5000, 5000)，速度=1 (最快)\n";
    auto start = std::chrono::high_resolution_clock::now();
    stage.MoveXYtoAbsoluteWithSpeed(5000, 5000, 1, 1);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "  用时: " << duration << " ms\n\n";

    // 测试2: 中速移动 (速度5)
    std::cout << "【测试2】中速移动到 (0, 0)，速度=5\n";
    start = std::chrono::high_resolution_clock::now();
    stage.MoveXYtoAbsoluteWithSpeed(0, 0, 5, 5);
    std::this_thread::sleep_for(std::chrono::seconds(3));
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "  用时: " << duration << " ms\n\n";

    // 测试3: 慢速移动 (速度9)
    std::cout << "【测试3】慢速移动到 (2000, 2000)，速度=9 (最慢)\n";
    start = std::chrono::high_resolution_clock::now();
    stage.MoveXYtoAbsoluteWithSpeed(2000, 2000, 9, 9);
    std::this_thread::sleep_for(std::chrono::seconds(3));
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "  用时: " << duration << " ms\n\n";

    // 测试4: XY不同速度
    std::cout << "【测试4】XY不同速度移动到 (5000, 0)，X速度=1，Y速度=5\n";
    stage.MoveXYtoAbsoluteWithSpeed(5000, 0, 1, 5);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "  (X轴快速，Y轴中速)\n\n";

    // 测试5: 相对移动测试
    std::cout << "【测试5】相对移动测试，速度=3\n";
    auto currentPos = stage.GetPositionCurrent();
    std::cout << "  当前位置: (" << currentPos.first << ", " << currentPos.second << ")\n";
    std::cout << "  相对移动: (+1000, +1000)\n";
    stage.MoveXYRelativeWithSpeed(1000, 1000, 3, 3);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    currentPos = stage.GetPositionCurrent();
    std::cout << "  新位置: (" << currentPos.first << ", " << currentPos.second << ")\n\n";

    // 测试6: Z轴不同速度
    double baseZ = stage.GetZPositionCurrent();
    std::cout << "【测试6】Z轴速度测试，基准位置: " << baseZ << " um\n";

    std::cout << "  Z轴快速移动 (速度=1)\n";
    moveZUpDown(stage, baseZ, 1000.0, 1);

    std::cout << "  Z轴中速移动 (速度=5)\n";
    moveZUpDown(stage, baseZ, 1000.0, 5);

    std::cout << "  Z轴慢速移动 (速度=9)\n";
    moveZUpDown(stage, baseZ, 1000.0, 9);

    // 返回原点
    std::cout << "\n【测试完成】返回原点 (0, 0)\n";
    stage.MoveXYtoAbsoluteWithSpeed(0, 0, 5, 5);
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

// 测试默认速度设置
void testDefaultSpeed(Stage& stage) {
    std::cout << "\n========================================\n";
    std::cout << "  默认速度设置测试\n";
    std::cout << "========================================\n\n";

    // 显示当前默认速度
    std::cout << "当前默认速度 - XY: " << stage.GetDefaultXYSpeed()
        << ", Z: " << stage.GetDefaultZSpeed() << "\n\n";

    // 设置新的默认速度
    std::cout << "【测试1】设置默认速度 XY=3, Z=5\n";
    stage.SetDefaultXYSpeed(3);
    stage.SetDefaultZSpeed(5);
    std::cout << "  新默认速度 - XY: " << stage.GetDefaultXYSpeed()
        << ", Z: " << stage.GetDefaultZSpeed() << "\n\n";

    // 使用默认速度移动（不带速度参数）
    std::cout << "【测试2】使用默认速度移动到 (3000, 3000)\n";
    stage.MoveXYtoAbsolute(3000, 3000);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "  (应使用速度=3)\n\n";

    std::cout << "【测试3】使用默认速度移动Z轴\n";
    double baseZ = stage.GetZPositionCurrent();
    stage.MoveZtoAbsolute(baseZ + 500);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    stage.MoveZtoAbsolute(baseZ);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::cout << "  (应使用速度=5)\n\n";

    // 恢复默认速度
    std::cout << "【测试4】恢复默认速度为 XY=9, Z=9\n";
    stage.SetDefaultXYSpeed(9);
    stage.SetDefaultZSpeed(9);
    std::cout << "  恢复后速度 - XY: " << stage.GetDefaultXYSpeed()
        << ", Z: " << stage.GetDefaultZSpeed() << "\n\n";

    // 测试无效速度
    std::cout << "【测试5】尝试设置无效速度 (20)\n";
    stage.SetDefaultXYSpeed(20);  // 应该会警告
    std::cout << "  当前XY速度: " << stage.GetDefaultXYSpeed() << " (应该未改变)\n\n";
}

// Z字形扫描（带速度控制）
void zigzagScanWithSpeed(Stage& stage) {
    std::cout << "\n========================================\n";
    std::cout << "  Z字形扫描测试 (速度控制)\n";
    std::cout << "========================================\n\n";

    const double maxX = 6000.0;
    const double minX = -6000.0;
    const double maxY = 6000.0;
    const double step = 2000.0;
    const int scanSpeed = 5;  // 扫描速度 (中速)
    const int zSpeed = 7;     // Z轴速度 (稍慢)

    double baseZPosition = stage.GetZPositionCurrent();

    std::cout << "扫描参数:\n";
    std::cout << "  X范围: " << minX << " ~ " << maxX << " um\n";
    std::cout << "  Y范围: 0 ~ " << maxY << " um\n";
    std::cout << "  步长: " << step << " um\n";
    std::cout << "  XY速度: " << scanSpeed << "\n";
    std::cout << "  Z速度: " << zSpeed << "\n";
    std::cout << "  基准Z: " << baseZPosition << " um\n\n";

    // 移动到起点
    std::cout << "[初始化] 移动到起点 (0, 0)\n";
    stage.MoveXYtoAbsoluteWithSpeed(0, 0, scanSpeed, scanSpeed);
    std::this_thread::sleep_for(std::chrono::seconds(2));

    double currentY = 0.0;
    bool movingRight = true;
    int pointCount = 0;

    // Z字移动主循环
    while (currentY <= maxY) {
        if (movingRight) {
            // 向右逐步移动
            for (double x = minX; x <= maxX; x += step) {
                pointCount++;
                std::cout << "[点" << pointCount << "] 移动到 ("
                    << x << ", " << currentY << ")\n";
                stage.MoveXYtoAbsoluteWithSpeed(clamp(x, minX, maxX), currentY,
                    scanSpeed, scanSpeed);
                std::this_thread::sleep_for(std::chrono::milliseconds(1500));

                // Z轴上下移动（模拟聚焦）
                baseZPosition = stage.GetZPositionCurrent();
                moveZUpDown(stage, baseZPosition, 300.0, zSpeed);
            }
        }
        else {
            // 向左逐步移动
            for (double x = maxX; x >= minX; x -= step) {
                pointCount++;
                std::cout << "[点" << pointCount << "] 移动到 ("
                    << x << ", " << currentY << ")\n";
                stage.MoveXYtoAbsoluteWithSpeed(clamp(x, minX, maxX), currentY,
                    scanSpeed, scanSpeed);
                std::this_thread::sleep_for(std::chrono::milliseconds(1500));

                // Z轴上下移动（模拟聚焦）
                baseZPosition = stage.GetZPositionCurrent();
                moveZUpDown(stage, baseZPosition, 300.0, zSpeed);
            }
        }

        // 向上移动一步
        currentY += step;
        if (currentY > maxY) break;

        std::cout << "[行切换] 移动到 Y=" << currentY << "\n";
        stage.MoveXYtoAbsoluteWithSpeed(movingRight ? maxX : minX, currentY,
            scanSpeed, scanSpeed);
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));

        baseZPosition = stage.GetZPositionCurrent();
        moveZUpDown(stage, baseZPosition, 300.0, zSpeed);

        // 切换移动方向
        movingRight = !movingRight;
    }

    std::cout << "\n扫描完成! 总共扫描 " << pointCount << " 个点\n";

    // 返回原点
    std::cout << "\n[完成] 返回原点 (0, 0)\n";
    stage.MoveXYtoAbsoluteWithSpeed(0, 0, scanSpeed, scanSpeed);
    stage.MoveZtoAbsoluteWithSpeed(baseZPosition, zSpeed);
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

int main() {
    Stage stage;

    // 连接设备
    std::cout << "========================================\n";
    std::cout << "  Stage控制系统 - 速度模式测试\n";
    std::cout << "========================================\n\n";

    std::cout << "正在连接载物台...\n";
    stage.ConnectStage();
    std::cout << "连接成功!\n";

    // 获取初始位置
    auto initialPos = stage.GetPositionCurrent();
    double initialZ = stage.GetZPositionCurrent();
    std::cout << "\n初始位置:\n";
    std::cout << "  X: " << initialPos.first << " um\n";
    std::cout << "  Y: " << initialPos.second << " um\n";
    std::cout << "  Z: " << initialZ << " um\n";

    // 运行各种测试
    int choice;
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "  请选择测试项目:\n";
        std::cout << "========================================\n";
        std::cout << "  1. 速度模式测试\n";
        std::cout << "  2. 默认速度设置测试\n";
        std::cout << "  3. Z字形扫描测试\n";
        std::cout << "  4. 运行所有测试\n";
        std::cout << "  0. 退出\n";
        std::cout << "========================================\n";
        std::cout << "请输入选项: ";

        std::cin >> choice;

        switch (choice) {
        case 1:
            testSpeedModes(stage);
            break;
        case 2:
            testDefaultSpeed(stage);
            break;
        case 3:
            zigzagScanWithSpeed(stage);
            break;
        case 4:
            testSpeedModes(stage);
            testDefaultSpeed(stage);
            zigzagScanWithSpeed(stage);
            break;
        case 0:
            std::cout << "\n程序退出\n";
            return 0;
        default:
            std::cout << "\n无效选项，请重新选择\n";
        }
    }

    return 0;
}
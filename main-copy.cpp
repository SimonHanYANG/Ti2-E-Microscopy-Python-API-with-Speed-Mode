//#include "StageClass.h"
//#include <iostream>
//#include <iomanip>
//#include <chrono>
//#include <thread>
//#include <cmath>
//
//// 坐标限幅函数
//double clamp(double value, double min, double max) {
//    return std::fmin(std::fmax(value, min), max);
//}
//
//int main() {
//    Stage stage;
//    const double maxX = 1000.0;
//    const double minX = -1000.0;
//    const double maxY = 1000.0;
//    const double step = 100.0;
//
//    // 连接设备
//    std::cout << "Connecting to stage...\n";
//    stage.ConnectStage();
//
//    // 初始化位置
//    std::cout << "\n[初始化] 移动到原点 (0, 0)\n";
//    stage.MoveXYtoAbsolute(0, 0);
//    std::this_thread::sleep_for(std::chrono::seconds(1));
//
//    double currentY = 0.0;
//    bool movingRight = true;  // 初始向右移动
//
//    // Z字移动主循环
//    while (currentY < maxY) {
//        if (movingRight) {
//            // 向右逐步移动
//            for (double x = 0; x <= maxX; x += step) {
//                std::cout << "[向右] 移动到 (" << x << ", " << currentY << ")\n";
//                stage.MoveXYtoAbsolute(clamp(x, minX, maxX), currentY);
//                std::this_thread::sleep_for(std::chrono::seconds(1));
//            }
//        }
//        else {
//            // 向左逐步移动
//            for (double x = maxX; x >= minX; x -= step) {
//                std::cout << "[向左] 移动到 (" << x << ", " << currentY << ")\n";
//                stage.MoveXYtoAbsolute(clamp(x, minX, maxX), currentY);
//                std::this_thread::sleep_for(std::chrono::seconds(1));
//            }
//        }
//
//        // 向上移动一步
//        currentY = clamp(currentY + step, 0, maxY);
//        std::cout << "[向上] 移动到 Y=" << currentY << "\n";
//        stage.MoveXYtoAbsolute(movingRight ? maxX : minX, currentY);
//        std::this_thread::sleep_for(std::chrono::seconds(1));
//
//        // 切换移动方向
//        movingRight = !movingRight;
//    }
//
//    // 最终精确移动到目标点
//    std::cout << "\n[终局] 精确移动到 (1000, 1000)\n";
//    stage.MoveXYtoAbsolute(1000, 1000);
//    std::this_thread::sleep_for(std::chrono::seconds(1));
//
//    // 返回原点
//    std::cout << "\n[完成] 返回原点 (0, 0)\n";
//    stage.MoveXYtoAbsolute(0, 0);
//
//    return 0;
//}
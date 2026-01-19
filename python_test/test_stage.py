import ctypes
import time
import os

# 加载 DLL
# dll_path = r"D:\SimonWorkspace\StageCPP\x64\Debug\StageCPP.dll"
dll_path = r"D:\SimonWorkspace\StageCPP\python_test\Ti2E_APIwSpeed\StageCPP.dll"

# 检查 DLL 文件是否存在
if not os.path.exists(dll_path):
    print(f"错误: 找不到 DLL 文件: {dll_path}")
    exit(1)

# 加载 DLL
stage_dll = ctypes.CDLL(dll_path)

# 定义函数签名
# 连接舞台
stage_dll.ConnectStage.argtypes = []
stage_dll.ConnectStage.restype = None

# 带速度的移动函数
stage_dll.MoveXYtoAbsoluteWithSpeed.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_int, ctypes.c_int]
stage_dll.MoveXYtoAbsoluteWithSpeed.restype = None

stage_dll.MoveZtoAbsoluteWithSpeed.argtypes = [ctypes.c_double, ctypes.c_int]
stage_dll.MoveZtoAbsoluteWithSpeed.restype = None

stage_dll.MoveXYRelativeWithSpeed.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_int, ctypes.c_int]
stage_dll.MoveXYRelativeWithSpeed.restype = None

# 速度设置函数
stage_dll.SetDefaultXYSpeed.argtypes = [ctypes.c_int]
stage_dll.SetDefaultXYSpeed.restype = None

stage_dll.SetDefaultZSpeed.argtypes = [ctypes.c_int]
stage_dll.SetDefaultZSpeed.restype = None

stage_dll.GetDefaultXYSpeed.argtypes = []
stage_dll.GetDefaultXYSpeed.restype = ctypes.c_int

stage_dll.GetDefaultZSpeed.argtypes = []
stage_dll.GetDefaultZSpeed.restype = ctypes.c_int

# 获取位置函数
stage_dll.GetPositionCurrent.argtypes = [ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double)]
stage_dll.GetPositionCurrent.restype = None

stage_dll.GetZPositionCurrent.argtypes = []
stage_dll.GetZPositionCurrent.restype = ctypes.c_double


def get_xy_position():
    """获取当前 XY 位置"""
    x = ctypes.c_double()
    y = ctypes.c_double()
    stage_dll.GetPositionCurrent(ctypes.byref(x), ctypes.byref(y))
    return x.value, y.value


def get_z_position():
    """获取当前 Z 位置"""
    return stage_dll.GetZPositionCurrent()


def main():
    print("=" * 60)
    print("舞台控制 DLL 测试程序 - 速度模式测试")
    print("=" * 60)
    
    # 1. 连接舞台
    print("\n[1] 连接舞台...")
    stage_dll.ConnectStage()
    time.sleep(1)
    
    # 2. 获取初始位置
    print("\n[2] 获取初始位置...")
    x, y = get_xy_position()
    z = get_z_position()
    print(f"    初始位置: X={x:.2f} μm, Y={y:.2f} μm, Z={z:.2f} μm")
    
    # 3. 测试默认速度设置
    print("\n[3] 测试速度设置...")
    print(f"    当前默认 XY 速度: {stage_dll.GetDefaultXYSpeed()}")
    print(f"    当前默认 Z 速度: {stage_dll.GetDefaultZSpeed()}")
    
    print("    设置新的默认速度: XY=5, Z=5")
    stage_dll.SetDefaultXYSpeed(5)
    stage_dll.SetDefaultZSpeed(5)
    print(f"    新的默认 XY 速度: {stage_dll.GetDefaultXYSpeed()}")
    print(f"    新的默认 Z 速度: {stage_dll.GetDefaultZSpeed()}")
    
    # 4. 测试带速度参数的 XY 绝对移动
    print("\n[4] 测试 XY 绝对移动 (不同速度)...")
    
    # 速度 1 (最快: 25.00mm/sec)
    print("    [4.1] 以速度 1 (25.00mm/sec) 移动到 (1000, 1000)...")
    start_time = time.time()
    stage_dll.MoveXYtoAbsoluteWithSpeed(1000.0, 1000.0, 1, 1)
    time.sleep(2)  # 等待移动完成
    elapsed = time.time() - start_time
    x, y = get_xy_position()
    print(f"        移动完成: X={x:.2f} μm, Y={y:.2f} μm (耗时 {elapsed:.2f}s)")
    
    # 速度 5 (中速: 5.00mm/sec)
    print("    [4.2] 以速度 5 (5.00mm/sec) 移动到 (2000, 2000)...")
    start_time = time.time()
    stage_dll.MoveXYtoAbsoluteWithSpeed(2000.0, 2000.0, 5, 5)
    time.sleep(2)
    elapsed = time.time() - start_time
    x, y = get_xy_position()
    print(f"        移动完成: X={x:.2f} μm, Y={y:.2f} μm (耗时 {elapsed:.2f}s)")
    
    # 速度 9 (慢速: 0.25mm/sec)
    print("    [4.3] 以速度 9 (0.25mm/sec) 移动到 (3000, 3000)...")
    start_time = time.time()
    stage_dll.MoveXYtoAbsoluteWithSpeed(3000.0, 3000.0, 9, 9)
    time.sleep(3)
    elapsed = time.time() - start_time
    x, y = get_xy_position()
    print(f"        移动完成: X={x:.2f} μm, Y={y:.2f} μm (耗时 {elapsed:.2f}s)")
    
    # 5. 测试带速度参数的相对移动
    print("\n[5] 测试 XY 相对移动 (速度 3)...")
    x_before, y_before = get_xy_position()
    print(f"    移动前位置: X={x_before:.2f} μm, Y={y_before:.2f} μm")
    print("    相对移动: ΔX=500 μm, ΔY=-500 μm, 速度=3 (17.00mm/sec)")
    
    start_time = time.time()
    stage_dll.MoveXYRelativeWithSpeed(500.0, -500.0, 3, 3)
    time.sleep(2)
    elapsed = time.time() - start_time
    
    x_after, y_after = get_xy_position()
    print(f"    移动后位置: X={x_after:.2f} μm, Y={y_after:.2f} μm (耗时 {elapsed:.2f}s)")
    print(f"    实际位移: ΔX={x_after-x_before:.2f} μm, ΔY={y_after-y_before:.2f} μm")
    
    # 6. 测试 Z 轴移动
    print("\n[6] 测试 Z 轴移动 (不同速度)...")
    z_initial = get_z_position()
    print(f"    初始 Z 位置: {z_initial:.2f} μm")
    
    # 速度 7 (1.00mm/sec)
    print("    [6.1] 以速度 7 (1.00mm/sec) 移动到 Z=5000 μm...")
    start_time = time.time()
    stage_dll.MoveZtoAbsoluteWithSpeed(5000.0, 7)
    time.sleep(2)
    elapsed = time.time() - start_time
    z = get_z_position()
    print(f"        移动完成: Z={z:.2f} μm (耗时 {elapsed:.2f}s)")
    
    # 速度 9 (0.50mm/sec)
    print("    [6.2] 以速度 9 (0.50mm/sec) 移动回 Z={z_initial:.2f} μm...")
    start_time = time.time()
    stage_dll.MoveZtoAbsoluteWithSpeed(z_initial, 9)
    time.sleep(2)
    elapsed = time.time() - start_time
    z = get_z_position()
    print(f"        移动完成: Z={z:.2f} μm (耗时 {elapsed:.2f}s)")
    
    # 7. 最终位置
    print("\n[7] 最终位置...")
    x, y = get_xy_position()
    z = get_z_position()
    print(f"    最终位置: X={x:.2f} μm, Y={y:.2f} μm, Z={z:.2f} μm")
    
    print("\n" + "=" * 60)
    print("测试完成!")
    print("=" * 60)


if __name__ == "__main__":
    try:
        main()
    except Exception as e:
        print(f"\n错误: {e}")
        import traceback
        traceback.print_exc()
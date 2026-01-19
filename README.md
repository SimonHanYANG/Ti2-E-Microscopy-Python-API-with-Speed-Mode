# Ti2-E API 2 Python Generation
## 项目生成 DLL (python dll generator) 以及 EXE (main.cpp test)

### 方法1：修改项目配置类型（推荐）

1. **右键点击项目** → **属性**
2. **配置属性** → **常规** → **配置类型**
3. 将 **动态库 (.dll)** 改为 **应用程序 (.exe)**
4. 点击 **应用** 和 **确定**
5. 重新生成项目

### 方法2：创建新的项目配置

如果你需要同时支持 DLL 和 EXE 两种模式，可以创建两个配置：

#### 步骤：

1. **生成** → **配置管理器**

2. **活动解决方案配置** → **<新建...>**

3. 创建两个配置：
   - **DLL_Build** - 用于生成 Python DLL
   - **EXE_Build** - 用于生成测试可执行文件

4. 为 **EXE_Build** 配置：
   - **项目属性** → **常规** → **配置类型** → **应用程序 (.exe)**
   - **高级** → **目标文件扩展名** → `.exe`

5. 为 **DLL_Build** 配置：
   - **项目属性** → **常规** → **配置类型** → **动态库 (.dll)**
   - **高级** → **目标文件扩展名** → `.dll`

6. **文件排除设置**：

   对于 **EXE_Build**：
   - 右键 `python_ti2e_stage.cpp` → 属性 → C/C++ → 常规 → 从生成中排除 → **是**
   - 包含 `main.cpp` 和 `StageClass.cpp`

   对于 **DLL_Build**：
   - 右键 `main.cpp` → 属性 → C/C++ → 常规 → 从生成中排除 → **是**
   - 包含 `python_ti2e_stage.cpp` 和 `StageClass.cpp`

### 方法3：快速修复（临时）

如果只是想快速测试，直接：

1. **项目属性** → **配置属性** → **常规**
2. **配置类型** → 改为 **应用程序 (.exe)**
3. **目标文件名** → 改为 `$(ProjectName)` （去掉 .dll 后缀）
4. **链接器** → **高级** → **入口点** → 留空或设为 `mainCRTStartup`
5. **重新生成解决方案**

### 验证配置

修改后，检查以下设置：

**项目属性 → 常规**：
```
配置类型: 应用程序 (.exe)
目标文件扩展名: .exe
```

**项目属性 → 链接器 → 系统**：
```
子系统: 控制台 (/SUBSYSTEM:CONSOLE)
```

**项目属性 → 链接器 → 高级**：
```
入口点: (留空，使用默认的 mainCRTStartup)
```

### 推荐的项目结构

如果需要同时维护 DLL 和 EXE：

```
StageCpp/
├── StageClass.h           # 共用
├── StageClass.cpp         # 共用
├── python_ti2e_stage.cpp  # 仅用于 DLL
└── main.cpp               # 仅用于 EXE
```

**最佳实践**：创建两个项目或两个配置：
- **StageCpp_DLL** - 生成 Python 调用的 DLL
- **StageCpp_Test** - 生成测试用的 EXE

这样可以避免配置冲突，更清晰明了。

### 快速解决步骤总结：

1. 右键项目 → 属性
2. 配置属性 → 常规 → 配置类型 → **应用程序 (.exe)**
3. 右键 `python_ti2e_stage.cpp` → 属性 → 从生成中排除 → **是**
4. 重新生成解决方案
5. 运行程序（F5 或 Ctrl+F5）

完成以上步骤后，应该就能正常运行 main.cpp 了！



## After generating the dll file under VS2019

- Bug Release
```md
运行报错：Traceback (most recent call last):
File "D:\SimonWorkspace\StageCPP\python_test\test_stage.py", line 15, in <module>
stage_dll = ctypes.CDLL(dll_path)
File "E:\Anaconda3\envs\laserSpermHan\lib\ctypes_init_.py", line 374, in init
self._handle = _dlopen(self._name, mode)
FileNotFoundError: Could not find module 'D:\SimonWorkspace\StageCPP\python_test\Debug\StageCPP.dll' (or one of its dependencies). Try using the full path with constructor syntax.
```
> 这个错误是因为 DLL 找不到它所依赖的其他 DLL 文件。你的 StageCPP.dll 依赖于 new_mic_sdk2.dll 等库文件。

- API File Structure:
    - StageCPP.dll
    - Ti2_Mic_Driver.dll
    - Ti2_Mic_Driver.lib
    - StageCPP.lib
    - StageCPP.exp
    - StageCPP.pdb
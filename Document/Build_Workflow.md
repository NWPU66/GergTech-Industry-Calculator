# CMake + vcpkg + MSVC 编译工作流

> 本文档记录在 Windows 环境下使用 CMake 4.3 + vcpkg + MSVC 搭建 C++17 项目的完整流程。

## 1. 工具链总览

| 工具  | 版本        | 路径                                                                                         |
| ----- | ----------- | -------------------------------------------------------------------------------------------- |
| CMake | 4.3.3       | `E:\cmake-4.3.3-windows-x86_64\bin\cmake.exe`                                                |
| vcpkg | 最新        | `E:\vcpkg\vcpkg.exe`                                                                         |
| MSVC  | 14.42.34433 | `E:\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.42.34433\bin\Hostx64\x64\cl.exe` |

### 确保工具链在 PATH 中

在开发终端（Developer Command Prompt for VS 2022 或普通 PowerShell）中：

```powershell
# 将 CMake 和 vcpkg 加入 PATH（当前会话）
$env:PATH = "E:\cmake-4.3.3-windows-x86_64\bin;" + $env:PATH
$env:PATH = "E:\vcpkg;" + $env:PATH

# 验证
cmake --version
vcpkg version
cl.exe
```

---

## 2. vcpkg 配置

### 2.1 依赖库清单

| 库            | vcpkg 包名                                        | 用途                                          |
| ------------- | ------------------------------------------------- | --------------------------------------------- |
| GLFW          | `glfw3`                                           | 窗口创建、输入事件                            |
| Vulkan        | `vulkan`                                          | 图形渲染 API（包含头文件和 loader）           |
| Dear ImGui    | `imgui[docking-core,glfw-binding,vulkan-binding]` | 即时模式 GUI + Docking 分支                   |
| nlohmann/json | `nlohmann-json`                                   | JSON 序列化/反序列化                          |
| Volk          | `volk`                                            | Vulkan 扩展加载器（可选，简化 Vulkan 初始化） |

### 2.2 安装依赖

```powershell
# 为 x64-windows triplet 安装所有依赖
vcpkg install glfw3:x64-windows
vcpkg install vulkan:x64-windows
vcpkg install imgui[docking-core,glfw-binding,vulkan-binding]:x64-windows
vcpkg install nlohmann-json:x64-windows
vcpkg install volk:x64-windows

# 集成到 MSVC（全局）
vcpkg integrate install
```

### 2.3 triplet 说明

- 使用 `x64-windows`（64 位动态链接）
- 不使用 `x64-windows-static`（避免静态链接 Vulkan loader 时的复杂性）

---

## 3. CMake 项目配置

### 3.1 项目根目录 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.21)
project(GTIC VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# vcpkg toolchain
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "vcpkg toolchain file")
endif()

# Find packages
find_package(glfw3 CONFIG REQUIRED)
find_package(Vulkan REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

# Core library (static lib, no UI dependencies)
add_library(GTIC_Core STATIC
    Source/Core/Material.cpp
    Source/Core/Recipe.cpp
    Source/Core/MachineConfig.cpp
    Source/Core/Machine.cpp
    Source/Core/RecipeNode.cpp
    Source/Core/Connection.cpp
    Source/Core/ProductionGraph.cpp
    Source/Core/RecipeCalculation.cpp
    Source/Core/Serializer.cpp
)

target_include_directories(GTIC_Core PUBLIC Source/Core)
target_link_libraries(GTIC_Core PUBLIC nlohmann_json::nlohmann_json)

# App library
add_library(GTIC_App STATIC
    Source/App/Application.cpp
    Source/App/Commands.cpp
)

target_include_directories(GTIC_App PUBLIC Source/App)
target_link_libraries(GTIC_App PUBLIC GTIC_Core)

# Main executable
add_executable(GTIC
    Source/main.cpp
    Source/UI/MainWindow.cpp
    Source/UI/NodeGraphCanvas.cpp
    Source/UI/NodeEditorPanel.cpp
    Source/UI/Renderer.cpp
)

target_include_directories(GTIC PRIVATE Source/UI)
target_link_libraries(GTIC PRIVATE
    GTIC_App
    glfw3
    Vulkan::Vulkan
    imgui::imgui
)
```

### 3.2 关键 CMake 变量

| 变量                   | 值                             | 说明                         |
| ---------------------- | ------------------------------ | ---------------------------- |
| `CMAKE_CXX_STANDARD`   | `17`                           | C++17                        |
| `CMAKE_TOOLCHAIN_FILE` | vcpkg 工具链                   | 由 `VCPKG_ROOT` 环境变量推导 |
| `CMAKE_GENERATOR`      | 可指定 `Visual Studio 17 2022` | MSVC 生成器                  |

---

## 4. 编译流程

### 4.1 方法一：CMake 命令行（推荐）

```powershell
# 设置环境变量
$env:VCPKG_ROOT = "E:\vcpkg"

# 从项目根目录执行
cd E:\Study\CodeProj\GergTech-Industry-Calculator

# 配置（使用 MSVC 生成器）
cmake --preset default `
    -DCMAKE_TOOLCHAIN_FILE="E:/vcpkg/scripts/buildsystems/vcpkg.cmake" `
    -B Build

# 编译
cmake --build Build --config Release

# 产物位于 Build/Release/GTIC.exe
```

---

## 5. 常见问题

### 5.1 vcpkg 找不到包

```powershell
# 更新 vcpkg 端口列表
cd E:\vcpkg
git pull
.\bootstrap-vcpkg.bat
```

### 5.2 CMake 找不到 vcpkg 安装的包

确保 `CMAKE_TOOLCHAIN_FILE` 指向正确的 vcpkg.cmake：

```powershell
$env:VCPKG_ROOT = "E:\vcpkg"
# 或在 CMake 命令行中显式指定
-DCMAKE_TOOLCHAIN_FILE=E:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

### 5.3 imgui docking 分支

vcpkg 的 `imgui[docking-core]` feature 会拉取包含 docking 分支的 ImGui。如果不需要 docking 功能，使用 `imgui[core]` 即可。但我们使用 docking 以支持更灵活的窗口布局。

### 5.4 Vulkan SDK

除了 vcpkg 中的 Vulkan 头文件，还需要安装 [Vulkan SDK](https://vulkan.lunarg.com/) 以获得 `vulkan-1.dll` 和验证层。

---

## 6. CI/CD 考量（未来）

- 使用 GitHub Actions，`windows-latest` runner 自带 MSVC + CMake
- vcpkg 可通过 `actions/cache` 缓存 `vcpkg_installed/` 目录加速构建
- 不建议在 CI 中使用 `vcpkg integrate install`，直接通过 toolchain file 引用即可

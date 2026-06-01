# CMake + Ninja + MSVC + vcpkg 编译工作流

> 本文档记录在 Windows 环境下使用 CMake 4.3 + Ninja + MSVC + vcpkg 搭建 C++17 项目的完整流程。

## 1. 工具链总览

| 工具  | 版本        | 路径                                                                                         |
| ----- | ----------- | -------------------------------------------------------------------------------------------- |
| CMake | 4.3.3       | `E:\cmake-4.3.3-windows-x86_64\bin\cmake.exe`                                                |
| Ninja | —           | `E:\ninja\ninja.exe`                                                                         |
| MSVC  | 14.42.34433 | `E:\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.42.34433\bin\Hostx64\x64\cl.exe` |
| vcpkg | 最新        | `E:\vcpkg\vcpkg.exe`                                                                         |

### 确保工具链在 PATH 中

在开发终端（Developer Command Prompt for VS 2022 或普通 PowerShell）中：

```powershell
# 将 CMake、Ninja 和 vcpkg 加入 PATH（当前会话）
$env:PATH = "E:\cmake-4.3.3-windows-x86_64\bin;" + $env:PATH
$env:PATH = "E:\ninja;" + $env:PATH
$env:PATH = "E:\vcpkg;" + $env:PATH

# 验证
cmake --version
ninja --version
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

### 2.2 安装依赖

```powershell
# 为 x64-windows triplet 安装所有依赖
vcpkg install glfw3:x64-windows
vcpkg install vulkan:x64-windows
vcpkg install imgui[docking-core,glfw-binding,vulkan-binding]:x64-windows
vcpkg install nlohmann-json:x64-windows
```

### 2.3 triplet 说明

- 使用 `x64-windows`（64 位动态链接）
- 不使用 `x64-windows-static`（避免静态链接 Vulkan loader 时的复杂性）

---

## 3. CMake 项目配置

### 3.1 项目根目录 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.25)
project(GTIC VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "E:/vcpkg/scripts/buildsystems/vcpkg.cmake")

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
    Source/UI/UIRenderer.cpp
)

target_include_directories(GTIC PRIVATE Source)
target_link_libraries(GTIC PRIVATE
    GTIC_App
    glfw3
    Vulkan::Vulkan
    imgui::imgui
)
```

### 3.2 关键 CMake 变量

| 变量                     | 值             | 说明        |
| ------------------------ | -------------- | ----------- |
| `CMAKE_CXX_STANDARD`     | `17`           | C++17       |
| `CMAKE_TOOLCHAIN_FILE`   | vcpkg 工具链   | 静态写死路径 |
| `CMAKE_EXPORT_COMPILE_COMMANDS` | `ON`    | 生成 compile_commands.json（供 IDE/工具 使用） |

---

## 4. 编译流程

### 4.1 使用 Ninja 生成器（推荐）

Ninja 比 MSBuild 更快，且配合 `compile_commands.json` 能更好地支持 clangd 等语言服务器。

执行编译前，需先进入 MSVC 开发环境（设置 cl.exe 所需的环境变量）：

```powershell
# 方法一：在 Developer PowerShell for VS 2022 中直接执行
# 方法二：在普通 PowerShell 中先运行 vcvars64
& "E:\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

# 配置（使用 Ninja 生成器）
cmake -S "E:\Study\CodeProj\GergTech-Industry-Calculator" `
    -B "E:\Study\CodeProj\GergTech-Industry-Calculator\Build" `
    -G Ninja `
    -DCMAKE_BUILD_TYPE=Debug

# 编译
cmake --build Build

# 产物位于 Build/GTIC.exe
```

### 4.2 一键编译脚本

创建 `Script/build.ps1`：

```powershell
param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug"
)

$env:PATH = "E:\cmake-4.3.3-windows-x86_64\bin;" + $env:PATH
$env:PATH = "E:\ninja;" + $env:PATH

Push-Location "E:\Study\CodeProj\GergTech-Industry-Calculator"

cmake -S . -B Build -G Ninja -DCMAKE_BUILD_TYPE=$Config
if ($LASTEXITCODE -ne 0) { Pop-Location; exit $LASTEXITCODE }

cmake --build Build
if ($LASTEXITCODE -ne 0) { Pop-Location; exit $LASTEXITCODE }

Write-Host "Build ($Config) succeeded! Output: Build/GTIC.exe"
Pop-Location
```

---

## 5. 常见问题

### 5.1 Ninja 找不到 MSVC

Ninja 需要 MSVC 环境变量（`INCLUDE`, `LIB`, `PATH` 指向 cl.exe）。确保在 Developer PowerShell 中运行，或先执行 `vcvars64.bat`。

### 5.2 vcpkg 找不到包

```powershell
# 更新 vcpkg 端口列表
cd E:\vcpkg
git pull
.\bootstrap-vcpkg.bat
```

### 5.3 CMake 找不到 vcpkg 安装的包

确保 `CMAKE_TOOLCHAIN_FILE` 指向正确的 vcpkg.cmake。当前 CMakeLists.txt 中已写死路径：

```cmake
set(CMAKE_TOOLCHAIN_FILE "E:/vcpkg/scripts/buildsystems/vcpkg.cmake")
```

### 5.4 imgui docking 分支

vcpkg 的 `imgui[docking-core]` feature 会拉取包含 docking 分支的 ImGui。如果不需要 docking 功能，使用 `imgui[core]` 即可。但我们使用 docking 以支持更灵活的窗口布局。

### 5.5 Vulkan SDK

除了 vcpkg 中的 Vulkan 头文件，还需要安装 [Vulkan SDK](https://vulkan.lunarg.com/) 以获得 `vulkan-1.dll` 和验证层。

---

## 6. CI/CD 考量（未来）

- 使用 GitHub Actions，`windows-latest` runner 自带 MSVC + CMake + Ninja
- vcpkg 可通过 `actions/cache` 缓存 `vcpkg_installed/` 目录加速构建
- `CMAKE_EXPORT_COMPILE_COMMANDS` 已开启，CI 中可使用 clang-tidy 等静态分析工具

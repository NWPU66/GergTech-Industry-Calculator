# CLAUDE.md — GergTech Industry Calculator (GTIC)

## 项目简介

GTIC 是面向 Minecraft 整合包 GregTech 的产线比例计算工具，帮助玩家分析工业流程、计算配方物料比例、优化机器效率。

## 技术栈

- **语言**: C++17 (模块化 C++20 Modules 未启用)
- **构建**: CMake 4.3 + Ninja + vcpkg (triplet: `x64-windows`)
- **编译器**: MSVC (Visual Studio 2022 Community)
- **窗口**: GLFW 3.x
- **渲染**: Vulkan 1.x (VK_API_VERSION_1_4)
- **UI**: Dear ImGui (Docking 分支)
- **JSON**: nlohmann/json

## 工具链路径

| 工具            | 路径                                                                                         |
| --------------- | -------------------------------------------------------------------------------------------- |
| MSVC (`cl.exe`) | `E:\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.42.34433\bin\Hostx64\x64\cl.exe` |
| vcpkg           | `E:\vcpkg\vcpkg.exe`                                                                         |
| CMake           | `E:\cmake-4.3.3-windows-x86_64\bin\cmake.exe`                                                |
| Ninja           | `E:\ninja\ninja.exe`                                                                         |

## 项目结构

```
├── Asset/          # 2D/3D 资产、贴图、Shader
├── Build/          # 编译器输出
├── Document/       # 项目计划书、设计文档
├── Prompt/         # 提示词记录（Claude 开发用，不需参考）
├── Reference/      # 可参考的代码和文档
├── Script/         # 构建/打包脚本
└── Source/
    ├── main.cpp              # 程序入口（7 行）
    ├── Application/          # 应用层（生命周期编排）
    │   ├── Application.h
    │   └── Application.cpp
    ├── Core/                 # 核心库（纯 C++，零 UI 依赖）
    │   ├── Utility.h         # CONFIG_SINGLETON 宏
    │   ├── Recipe.h/.cpp     # Item 结构体 + Recipe 类
    │   ├── RecipeNode.h/.cpp # 节点：base/actual recipe + 传播
    │   ├── GraphEdge.h/.cpp  # 节点间连线（IBroadcastable）
    │   ├── Broadcast.h/.cpp  # IBroadcastable 接口
    │   └── ProductionGraph.h/.cpp  # 图容器（单例）
    └── UI/                   # UI 层（ImGui + Vulkan + GLFW）
        ├── UIRenderer.h/.cpp # Vulkan/ImGui/GLFW 初始化渲染
        ├── IWidget.h/.cpp    # 画布控件基类（PollEvent/DrawUI）
        ├── RecipeNode.h/.cpp # ui::RecipeNode 包装 core::RecipeNode
        ├── GraphEdge.h/.cpp  # ui::GraphEdge 包装 core::GraphEdge
        ├── GraphCanvas.h/.cpp# 画布控件容器（单例）
        ├── MainWindow.h/.cpp # 双面板布局 + 菜单栏
        ├── NodeEditor.h/.cpp # 右侧属性编辑面板
        └── SubWindow.h/.cpp  # DebugPanel + 全局 toggle 变量
```

## 命名空间体系

| 命名空间 | 所属 | 职责 |
|----------|------|------|
| `gtic::` | 全局 | 唯一顶层命名空间 |
| `gtic::core::` | Core | 数据结构 + 计算，零外部依赖 |
| `gtic::ui::` | UI | ImGui 渲染 + 事件处理 |

## 架构：三层分层

```
UI 层 (ui::) ──依赖──▶ Application ──依赖──▶ Core 层 (core::)
                        单例调度
```

### 分层规则

- **Core** (`core::`)：数据结构 + 计算逻辑，仅依赖 STL + nlohmann/json。不使用任何图形库类型
- **Application** (`gtic::`)：单例，管理完整生命周期（Init → Loop → Exit）。持有 GLFW window，协调 UIRenderer 和 Core 图
- **UI** (`ui::`)：ImGui 渲染 + Vulkan 后端 + 事件转发，不包含业务逻辑。`IWidget` 基类用于画布内控件

## 核心类设计

详见 `Document/GTIC_Design.md`，关键类：

### Core (`core::`)

| 类 | 职责 |
|----|------|
| `Item` | 物料：名称 + 数量 + 类别（Solid/Fluid）|
| `Recipe` | 配方：耗时、能耗、输入/输出物料列表、催化剂、特殊条件 |
| `RecipeNode` | 图中节点：base_recipe → actual_recipe → multiplier，in/out 边 |
| `GraphEdge` | 有向边：fromNode → toNode，IBroadcastable |
| `IBroadcastable` | 物料传播接口，`Broadcast(receiver, item)` |
| `ProductionGraph` | 图容器（单例）：持有 nodes + edges |

### UI (`ui::`)

| 类 | 职责 |
|----|------|
| `IWidget` | 画布控件抽象基类（`PollEvent()`, `DrawUI()`, `IsMouseOver()`）|
| `RecipeNode` | UI 节点：包装 `core::RecipeNode`，继承 IWidget |
| `GraphEdge` | UI 连线：包装 `core::GraphEdge`，继承 IWidget |
| `GraphCanvas` | 画布（单例）：`PollEvents()` + `DrawUI()`，事件优先与鼠标分发 |
| `NodeEditor` | 右侧属性编辑面板 |
| `MainWindow` | 双面板 70/30 布局 + 菜单栏 |
| `UIRenderer` | Vulkan/ImGui/GLFW 初始化 + 帧渲染循环（单例） |
| `DebugPanel` | 调试信息窗口 |

## 设计约定

| 约定 | 说明 |
|------|------|
| 单例模式 | Core/UI 类使用 `CONFIG_SINGLETON` 宏，Application 单例编排全局 |
| 控件分层 | `ui::RecipeNode` + `ui::GraphEdge` 均继承 `ui::IWidget`，各司 DrawUI/PollEvent |
| 事件优先级 | 画布内拖拽 > 端口点击 > 节点选中，`PollEvents()` 统一在 DrawUI 调用前处理 |
| UI 风格 | 使用设计令牌（颜色/字体/间距常量），后期切换像素风 |
| 文件格式 | JSON（`.gtic`），nlohmann/json |

## 当前阶段与 TODO

### 第一阶段（进行中）

- [x] 架构设计（当前迭代：单例 + IWidget 体系）
- [ ] ImGui + GLFW + Vulkan 最小可运行窗口
- [ ] 节点图画布基础交互（放置节点、连线）
- [ ] 配方物料传播算法（IBroadcastable 实现）
- [ ] Core 类完整公共接口
- [ ] JSON 保存/加载

### TODO（后续阶段）

- [ ] 节点拖拽、画布缩放、连线自动路由
- [ ] 配方数据库导入
- [ ] 模拟运行产线
- [ ] 像素风 UI 主题
- [ ] 无损/有损超频、并行处理
- [ ] 舱室性能影响计算

## 参考文档

- 设计文档: `Document/GTIC_Design.md`
- GTNH Wiki: https://gtnh.huijiwiki.com
- ImGui + GLFW + Vulkan 示例: `Reference/imgui/imgui_example_glfw_vulkan.cpp`
- GregTech 知识: `Document/GregTech_Knowledge.md`
- 编译工作流: `Document/Build_Workflow.md`
- ImGui+Vulkan 集成: `Document/ImGui_Vulkan_Integration.md`

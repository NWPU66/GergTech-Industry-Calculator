# CLAUDE.md — GergTech Industry Calculator (GTIC)

## 项目简介

GTIC 是面向 Minecraft 整合包 GregTech 的产线比例计算工具，帮助玩家分析工业流程、计算配方物料比例、优化机器效率。

## 技术栈

- **语言**: C++17
- **构建**: CMake 4.3 + Ninja + vcpkg (triplet: `x64-windows`)
- **编译器**: MSVC (Visual Studio 2022 Community)
- **窗口**: GLFW 3.x
- **渲染**: Vulkan 1.x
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
│   ├── imgui/      # ImGui GLFW+Vulkan 示例
│   └── GregTech/   # GTNH Wiki 资料
├── Script/         # 构建/打包脚本
└── Source/         # 项目源代码
    ├── Core/       # 核心库（纯 C++，零 UI 依赖）
    ├── App/        # 应用层（状态管理、命令/撤销）
    ├── UI/         # UI 层（ImGui + Vulkan + GLFW）
    └── main.cpp    # 程序入口
```

## 架构：三层分层

```
UI 层 ──依赖──▶ App 层 ──依赖──▶ Core 层
                      ▲
              UI 层可直接读取 Core 数据结构（只读，用于渲染）
```

- **Core**：数据结构 + 计算逻辑，仅依赖 STL + nlohmann/json
- **App**：应用生命周期、命令模式撤销栈、用户操作编排
- **UI**：ImGui 渲染 + 事件转发，不包含业务逻辑

## 核心类设计

详见 `Document/GTIC_Design.md`，关键类：

| 类                   | 职责                                                 |
| -------------------- | ---------------------------------------------------- |
| `Material`           | 物料名称 + 单位 + 类别                               |
| `Recipe`             | 配方：输入/输出物料、基础耗时/能耗、并行数、特殊条件 |
| `MachineConfig`      | 机器配置：电压等级、并行、超频、舱室等级             |
| `Machine`            | 抽象基类，`CalculateRecipe(base) → actual`           |
| `SingleBlockMachine` | 单方块机器（当前唯一实现）                           |
| `RecipeNode`         | 图中节点，持有 base_recipe + actual_recipe + Machine |
| `Connection`         | 节点间连线，严格一对一无向存储                       |
| `ProductionGraph`    | 产线图容器，拓扑排序，环检测                         |
| `Command`            | 撤销/重做基类                                        |

## 当前阶段与 TODO

### 第一阶段（进行中）

- [x] 架构设计
- [ ] ImGui + GLFW + Vulkan 最小可运行窗口
- [ ] 节点图画布基础交互（放置节点、连线）
- [ ] 配方物料传播算法
- [ ] SingleBlockMachine 耗时计算
- [ ] JSON 保存/加载

### TODO（后续阶段）

- [ ] 多方块机器（Furnace 等，Machine 子类扩展）
- [ ] 节点拖拽、画布缩放、连线自动路由
- [ ] 配方数据库从 GTNH 配置文件导入
- [ ] 模拟运行产线（时序模拟）
- [ ] 像素风 UI 主题
- [ ] 无损/有损超频、并行处理
- [ ] 舱室性能影响计算

## 开发约定

- **在编写代码之前**必须先完成设计文档并获得审查批准
- **在声称完成之前**必须先运行验证（编译通过、程序可启动）
- Core 库不依赖任何图形库（GLFW/Vulkan/ImGui）
- UI 风格使用设计令牌（颜色/字体/间距常量），以便后期切换像素风
- 文件格式使用 JSON（`.gtic` 扩展名），由 nlohmann/json 处理
- 产线图底层无向存储，展示为有向图

## 参考文档

- 设计文档: `Document/GTIC_Design.md`
- GTNH Wiki: https://gtnh.huijiwiki.com
- ImGui + GLFW + Vulkan 示例: `Reference/imgui/imgui_example_glfw_vulkan.cpp`
- GregTech 知识整理: `Document/GregTech_Knowledge.md`
- 编译工作流: `Document/Build_Workflow.md`
- ImGui+Vulkan 集成: `Document/ImGui_Vulkan_Integration.md`

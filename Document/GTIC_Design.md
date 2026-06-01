# GTIC (GergTech Industry Calculator) 设计文档

> 2026-05-30 | 项目初期架构设计

## 1. 项目概述

GTIC 是一款面向 Minecraft 整合包 GregTech 的产线计算工具。帮助玩家分析工业产线，计算配方物料比例，优化机器效率。

### 1.1 技术栈

| 层次   | 技术                      |
| ------ | ------------------------- |
| 语言   | C++17                     |
| 构建   | CMake 4.3 + vcpkg         |
| 编译器 | MSVC (Visual Studio 2022) |
| 窗口   | GLFW                      |
| 渲染   | Vulkan                    |
| UI     | Dear ImGui (Docking 分支) |

### 1.2 架构：三层分层

```
UI 层 ──依赖──▶ App 层 ──依赖──▶ Core 层
                      ▲
              UI 层可直接读取 Core 数据结构（只读，用于渲染）
```

- **Core**：纯 C++，零外部依赖（仅 STL + JSON 库），包含所有数据结构与计算逻辑
- **App**：应用状态管理、命令/撤销系统、用例编排
- **UI**：ImGui 渲染 + GLFW 窗口 + Vulkan 后端，负责展示与事件转发

---

## 2. 功能清单

### 2.1 第一阶段（当前）

| 功能           | 描述                                   | 状态   |
| -------------- | -------------------------------------- | ------ |
| 工艺流程节点图 | 无限画布，节点拖放，连线编辑，右键菜单 | 计划中 |
| 配方物料计算   | Enter 触发全图物料传播（双向）         | 计划中 |
| 配方耗时计算   | SingleBlockMachine 计算实际耗时和能耗  | 计划中 |

### 2.2 TODO / 未来功能

- [ ] 多方块机器支持（Furnace 等）—— Machine 子类扩展
- [ ] 节点拖拽、画布缩放、连线自动路由
- [ ] 高级配方功能（线圈温度等额外条件的验证）
- [ ] 配方数据库导入（从 GTNH 配置文件提取）
- [ ] 模拟运行产线（时序模拟，找瓶颈）
- [ ] 像素风 UI 主题（Minecraft 风格渲染）
- [ ] 无损/有损超频
- [ ] 并行处理
- [ ] 舱室性能影响

---

## 3. 核心数据模型

### 3.1 Material（物料）

```cpp
struct Material {
    std::string name;     // e.g. "Iron Ingot"
    std::string unit;     // "个" or "mB"
    enum Category { Item, Fluid } category;
};
```

### 3.2 Recipe（配方）

```cpp
struct Recipe {
    std::string name;
    float time;                            // 基础耗时 (秒)
    float eut;                             // 基础能耗 (EU/t)
    int num_concurrency;                   // 并行数 (配方自带)
    std::map<Material, float> input_material;
    std::map<Material, float> output_material;
    std::vector<std::string> extra_condition; // 特殊要求 e.g. "线圈温度>=1000K"
};
```

### 3.3 MachineConfig（机器配置）

```cpp
struct MachineConfig {
    std::string voltage_tier;       // "LV", "MV", "HV", "EV", "IV", ...
    int parallel_count = 1;
    int overclock_count = 0;
    bool is_lossless_overclock = false;
    std::string input_hatch_tier;
    std::string output_hatch_tier;
    std::string energy_hatch_tier;
};
```

### 3.4 Machine（抽象基类）

```cpp
class Machine {
public:
    MachineConfig config;
    virtual Recipe CalculateRecipe(const Recipe& base_recipe) = 0;
    virtual ~Machine() = default;
};
```

- **当前实现**：`SingleBlockMachine` — 单方块机器，无特殊能效加成
- **TODO**：`Furnace` 等多方块机器子类

### 3.5 RecipeNode（配方节点）

```cpp
class RecipeNode {
public:
    std::string id;
    Recipe base_recipe;                      // 配方模板
    Recipe actual_recipe;                     // 实际配方 (物料量+耗时被计算填充)
    std::unique_ptr<Machine> machine;         // 可选，无机器时无法计算耗时

    void update(const std::map<Material, float>& new_input);
    // 1. 按配方比例计算 actual_recipe 的物料数量
    // 2. 若 machine 存在，调用 CalculateRecipe 更新 time/eut
    // 3. 沿 Connection 通知相邻节点
};
```

### 3.6 Connection（连线）

```cpp
struct Connection {
    std::string id;
    std::string source_node_id;
    std::string source_material_name;
    std::string target_node_id;
    std::string target_material_name;
    float quantity;  // 此连线上的物料数量（由计算引擎更新）
};
```

连线采用**严格一对一模型**：一个配方输出口只能连接一个下游配方输入口。

### 3.7 ProductionGraph（产线图）

```cpp
class ProductionGraph {
public:
    std::map<std::string, RecipeNode> nodes;
    std::vector<Connection> connections;

    // 拓扑排序，检测环
    std::vector<std::string> topological_sort() const;
    bool has_cycle() const;
};
```

底层存储为无向图（Connection 不区分方向，仅记录两端节点），展示为有向图（根据物料流向渲染箭头）。

---

## 4. 物料传播算法

### 设计要点

- 无向图存储 → 展示为有向图（连线箭头由配方 input/output 语义决定方向）
- Enter 键触发全图计算
- 利用无环性保证算法终止

### 算法流程

```
Propagate(graph, trigger_node_id, new_input_material):
    1. 更新 trigger_node 的 actual_recipe 物料数量
    2. BFS 队列初始化：trigger_node 入队
    3. while 队列非空:
        a. 出队节点 n
        b. 对 n 的每条 Connection:
           - 取另一侧节点 m
           - 按配方比例换算 m 的物料数量
           - 若 m 的物料量发生变化且未访问过，m 入队
        c. 对每个被更新的节点，若有 machine 则重新计算 time/eut
    4. 通知 UI 刷新
```

### 传播公式

- 正向（沿输出方向）：`下游量 = 上游量 × (下游配方输入需求比例)`
- 反向（沿输入方向）：`上游量 = 下游量 × (上游配方输出比例) × (输入需求比例)`

---

## 5. 命令与撤销系统

```
Command (基类: execute() + undo())
├── AddNodeCommand
├── RemoveNodeCommand
├── AddConnectionCommand
├── RemoveConnectionCommand
├── EditQuantityCommand       # 修改数量 → 触发 Propagate
├── EditRecipeCommand
└── EditMachineConfigCommand
```

App 层维护 `deque<unique_ptr<Command>>` 撤销栈，Ctrl+Z 触发 `undo()`。

---

## 6. UI 布局

```
┌─────────────────────────────────────────────────┐
│  Menu Bar  (File / Edit / View / Help)          │
├────────────────────────┬────────────────────────┤
│                        │                        │
│   节点图编辑画布 (65%)  │   属性面板 (35%)       │
│                        │                        │
│   - 自由拖放节点       │   选中节点后显示：      │
│   - 缩放/平移画布      │   - Recipe 编辑区      │
│   - 创建/删除连线      │   - Machine 配置区      │
│   - 右键菜单添加节点   │   - 物料数量输入        │
│                        │   - 计算结果展示        │
├────────────────────────┴────────────────────────┤
│  Status Bar  (节点数 / 连线数 / 电压等级)       │
└─────────────────────────────────────────────────┘
```

### UI 风格策略

- 初期使用 ImGui 默认风格，但预先定义颜色/字体/间距常量（设计令牌）
- 后期切换像素风 UI 时仅需修改常量值，无需改动 UI 结构代码

---

## 7. 文件组织

```
Source/
├── Core/
│   ├── Material.h / .cpp
│   ├── Recipe.h / .cpp
│   ├── MachineConfig.h / .cpp
│   ├── Machine.h / .cpp              # Machine 基类 + SingleBlockMachine
│   ├── RecipeNode.h / .cpp
│   ├── Connection.h / .cpp
│   ├── ProductionGraph.h / .cpp
│   ├── RecipeCalculation.h / .cpp    # 物料传播 + 耗时/耗能计算
│   └── Serializer.h / .cpp           # JSON 序列化
│
├── App/
│   ├── Application.h / .cpp          # 应用生命周期管理
│   └── Commands.h / .cpp             # 命令封装 + 撤销栈
│
├── UI/
│   ├── MainWindow.h / .cpp           # 主窗口 + 菜单栏 + 布局
│   ├── NodeGraphCanvas.h / .cpp      # 节点图画布交互
│   ├── NodeEditorPanel.h / .cpp      # 右侧属性编辑面板
│   └── UIRenderer.h / .cpp             # Vulkan + ImGui + GLFW 统一初始化
│
└── main.cpp
```

---

## 8. 数据持久化

- 格式：**JSON**
- 序列化内容：完整的 `ProductionGraph`（节点、连线、所有属性）
- 文件扩展名：`.gtic`
- 库选择：`nlohmann/json`（通过 vcpkg 引入）

---

## 9. 工具链配置

| 工具  | 路径                                                                                         |
| ----- | -------------------------------------------------------------------------------------------- |
| MSVC  | `E:\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.42.34433\bin\Hostx64\x64\cl.exe` |
| vcpkg | `E:\vcpkg\vcpkg.exe`                                                                         |
| CMake | `E:\cmake-4.3.3-windows-x86_64\bin\cmake.exe`                                                |
| Ninja | `E:\ninja\ninja.exe`                                                                         |

- vcpkg triplet: `x64-windows`
- CMake 生成器: `Ninja`
- vcpkg 依赖: `glfw3`, `vulkan`, `imgui[docking]`, `nlohmann-json`

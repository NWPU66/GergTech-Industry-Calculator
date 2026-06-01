# GTIC (GergTech Industry Calculator) 设计文档

> 2026-06-01 | v2 — 单例架构 + IWidget 控件体系

## 1. 项目概述

GTIC 是一款面向 Minecraft 整合包 GregTech 的产线计算工具。帮助玩家分析工业产线，计算配方物料比例，优化机器效率。

### 1.1 技术栈

| 层次   | 技术                      |
| ------ | ------------------------- |
| 语言   | C++17                     |
| 构建   | CMake 4.3 + Ninja + vcpkg |
| 编译器 | MSVC (Visual Studio 2022) |
| 窗口   | GLFW                      |
| 渲染   | Vulkan 1.4                |
| UI     | Dear ImGui (Docking 分支) |

### 1.2 架构：三层分层

```
UI 层 (ui::) ──依赖──▶ Application ──依赖──▶ Core 层 (core::)
                        单例调度
```

- **Core** (`core::`)：纯 C++，零外部依赖（仅 STL），包含 Item、Recipe、RecipeNode、GraphEdge、ProductionGraph 等数据结构与传播接口
- **Application** (`gtic::`): 单例，管理完整 Init→Loop→Exit 生命周期，持有 GLFW window，协调 UIRenderer 与 Core 图
- **UI** (`ui::`)：ImGui 渲染 + Vulkan 后端 + 事件转发。所有画布控件继承 IWidget 基类

---

## 2. 功能清单

### 2.1 第一阶段（当前）

| 功能           | 描述                                   | 状态     |
| -------------- | -------------------------------------- | -------- |
| 架构骨架       | 单例 + IWidget 三层体系                | 进行中   |
| Vulkan 渲染    | ImGui + Vulkan + GLFW 初始化           | 已完成   |
| 双面板布局     | 70/30 画布/编辑器分栏 + 菜单栏         | 已完成   |
| 节点图画布     | GraphCanvas 容器 + IWidget 控件体系     | 框架完成 |
| 配方物料传播   | IBroadcastable 接口定义                | 接口定义 |
| Core 公共 API  | RecipeNode/GraphEdge/ProductionGraph   | 骨架完成 |

### 2.2 TODO / 未来功能

- [ ] 节点拖拽、画布缩放、连线自动路由
- [ ] 右侧 NodeEditor 属性编辑实现
- [ ] 配方物料传播算法实现（IBroadcastable 实现体）
- [ ] 配方耗时计算（SingleBlockMachine）
- [ ] JSON 序列化/反序列化 (.gtic)
- [ ] 多方块机器体系
- [ ] 配方数据库导入
- [ ] 模拟运行产线
- [ ] 像素风 UI 主题

---

## 3. 命名空间体系

| 命名空间          | 位置                         | 依赖                   |
| ----------------- | ---------------------------- | ---------------------- |
| `gtic`            | `Application/`               | Core, UI               |
| `gtic::core`      | `Core/`                      | 仅 STL                |
| `gtic::ui`        | `UI/`                        | Core, imgui, Vulkan, GLFW |

---

## 4. 核心数据模型（Core）

### 4.1 Item（物料）

```cpp
struct Item {
    enum class ItemCategory { None, Solid, Fluid };
    std::string m_name;
    float m_amount = 0.0f;
    ItemCategory m_category;
    std::string GetUnit() const;  // Solid → "units", Fluid → "mB"
};
```

### 4.2 Recipe（配方）

```cpp
class Recipe {
    // 全部私有成员，通过公共 getter/setter 访问
    std::string m_name;
    float m_time;       // 基础耗时 (s)
    float m_eut;        // 基础能耗 (EU/t)
    std::vector<Item> m_inputs;
    std::vector<Item> m_outputs;
    std::vector<Item> m_catalysts;          // 催化剂（可选）
    std::vector<std::string> m_extra_conditions; // 特殊条件
};
```

### 4.3 IBroadcastable（传播接口）

```cpp
class IBroadcastable {
    virtual void Broadcast(std::weak_ptr<const IBroadcastable> receiver,
                           Item newItem) const = 0;
};
```

仅 `RecipeNode` 和 `GraphEdge` 可广播。

### 4.4 RecipeNode（节点）

```cpp
class RecipeNode : public IBroadcastable {
    Recipe m_baseRecipe;
    Recipe m_actualRecipe;
    float m_actualRecipeMultiplier;          // actual / base 比例
    std::vector<weak_ptr<GraphEdge>> m_inEdges;
    std::vector<weak_ptr<GraphEdge>> m_outEdges;

    void UpdateActualRecipe();              // 重新计算耗时/能耗
};
```

### 4.5 GraphEdge（有向边）

```cpp
class GraphEdge : public IBroadcastable {
    const RecipeNode* m_fromNode;
    const RecipeNode* m_toNode;
};
```

### 4.6 ProductionGraph（图容器）

```cpp
class ProductionGraph {  // 单例
    std::vector<shared_ptr<RecipeNode>> m_nodes;
    std::vector<shared_ptr<GraphEdge>>  m_edges;
};
```

---

## 5. 物料传播算法

### 5.1 传播路径

通过 IBroadcastable 接口，沿 GraphEdge 方向传播：
```
RecipeNode (output) → GraphEdge → RecipeNode (input) → m_outEdges → ...
```

### 5.2 正向传播公式

`下游物质量 = 上游物质量 × (下游配方对应该物料的比例系数)`

### 5.3 更新流程

```
1. 用户在某节点输入新物料量
2. 节点调用 UpdateActualRecipe() 更新 m_actualRecipeMultiplier
3. 节点通过 m_outEdges 向相邻节点广播
4. 相邻节点接收后重复步骤 2-3
5. 利用无环性保证终止
```

---

## 6. UI 架构

### 6.1 控件体系

```
IWidget (抽象基类)
├── PollEvent() : void      ← 事件处理（拖拽/点击）
├── DrawUI()    : void      ← 渲染
└── IsMouseOver() : bool    ← 命中检测

ui::RecipeNode : IWidget     包装 core::RecipeNode
ui::GraphEdge  : IWidget     包装 core::GraphEdge
```

### 6.2 事件分发优先级

GraphCanvas::PollEvents() 按以下优先级处理鼠标事件：

```
1. 拖拽（鼠标按下 + 移动）— 取消其他事件
2. 左键点击
3. 右键点击 → 上下文菜单
4. 左键释放
5. 右键释放
```

### 6.3 UI 布局

```
┌─────────────────────────────────────────────────┐
│  Menu Bar  (Graph / View)                       │
├───────────────────────────┬─────────────────────┤
│                           │                     │
│   GraphCanvas (70%)       │  NodeEditor (30%)   │
│                           │                     │
│   - IWidget 控件容器      │  选中节点属性：     │
│   - RecipeNode 绘制/交互  │  - Name / Type      │
│   - GraphEdge 连线        │  - Color / Ports    │
│   - 右键菜单              │  - Connections      │
│                           │                     │
├───────────────────────────┴─────────────────────┤
│  子窗口: DemoWindow / DebugPanel                │
└─────────────────────────────────────────────────┘
```

---

## 7. 文件组织与实现状态

```
Source/
├── main.cpp                     ✅ Init → Loop → Exit
├── Application/
│   ├── Application.h            ✅ 单例，持有 GLFW window + selectedNode
│   └── Application.cpp          ✅ Init/Loop/Exit 骨架，LoadDefaultGraph 空
├── Core/
│   ├── Utility.h                ✅ CONFIG_SINGLETON 宏
│   ├── Recipe.h                 ✅ Item + Recipe 定义（成员 private）
│   ├── Recipe.cpp               ✅ GetUnit() 实现
│   ├── RecipeNode.h             ✅ 节点定义（IBroadcastable）
│   ├── RecipeNode.cpp           ⬜ 空
│   ├── GraphEdge.h              ✅ 有向边定义（IBroadcastable）
│   ├── GraphEdge.cpp            ⬜ 空
│   ├── Broadcast.h              ✅ IBroadcastable 接口
│   ├── Broadcast.cpp            ⬜ 空
│   ├── ProductionGraph.h        ✅ 图容器单例（骨架）
│   └── ProductionGraph.cpp      ⬜ 空
└── UI/
    ├── UIRenderer.h             ✅ Vulkan/ImGui 初始化声明
    ├── UIRenderer.cpp           ✅ Vulkan 初始化 + 帧循环完整实现
    ├── IWidget.h                ✅ 画布控件抽象基类
    ├── IWidget.cpp              ⬜ 空
    ├── RecipeNode.h             ✅ ui::RecipeNode (IWidget 继承)
    ├── RecipeNode.cpp           ⬜ 空
    ├── GraphEdge.h              ✅ ui::GraphEdge (IWidget 继承)
    ├── GraphEdge.cpp            ⬜ 空
    ├── GraphCanvas.h            ✅ 画布单例 + 控件容器
    ├── GraphCanvas.cpp          ⬜ PollEvents/DrawUI 骨架
    ├── MainWindow.h             ✅ 70/30 双面板布局声明
    ├── MainWindow.cpp           ✅ 布局 + 菜单栏实现
    ├── NodeEditor.h             ✅ 属性编辑面板声明
    ├── NodeEditor.cpp           ⬜ 骨架，选中节点为空
    ├── SubWindow.h              ✅ DebugPanel + toggle 变量
    └── SubWindow.cpp            ⬜ DebugPanel 空壳
```

状态标记：✅ 已完成 / ⬜ 待填充

---

## 8. 单例管理

所有单例使用统一的 `CONFIG_SINGLETON` 宏：

```cpp
// Utility.h
#define CONFIG_SINGLETON(className)
    static className &GetInstance() { static className instance; return instance; }
    // delete copy/move constructors & assignment operators
    className() = default;
    ~className() = default;
```

当前单例类：`Application`, `ProductionGraph`, `GraphCanvas`, `UIRenderer`

---

## 9. 数据持久化

- 格式：**JSON**
- 序列化内容：`ProductionGraph`（nodes + edges）
- 文件扩展名：`.gtic`
- 库：`nlohmann/json`（通过 vcpkg 引入）

---

## 10. 工具链配置

| 工具    | 路径                                                                                         |
| ------- | -------------------------------------------------------------------------------------------- |
| MSVC cl | `E:\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.42.34433\bin\Hostx64\x64\cl.exe` |
| vcpkg   | `E:\vcpkg\vcpkg.exe`                                                                         |
| CMake   | `E:\cmake-4.3.3-windows-x86_64\bin\cmake.exe`                                                |
| Ninja   | `E:\ninja\ninja.exe`                                                                         |

- CMake 最低版本: 3.25
- vcpkg triplet: `x64-windows`
- CMake 生成器: `Ninja`
- vcpkg 依赖: `glfw3`, `vulkan`, `imgui[docking-core,glfw-binding,vulkan-binding]`

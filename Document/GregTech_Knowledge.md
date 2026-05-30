# GregTech: New Horizons (GTNH) 工业玩法知识文档

> 本文档基于 GTNH 中文维基（灰机wiki）及社区资料整理，用于支撑 GTNH 工业计算器的开发。
> 适用版本：GTNH 2.7.0+，以最新稳定版（2.8.x）为主。

---

## 一、电压等级体系 (Voltage Tiers)

### 1.1 基础公式

GTNH 的电压等级遵循等比数列公式：

```
V(tier) = 8 × 4^tier
```

其中 `tier` 为等级序号（ULV=0，LV=1，MV=2，依此类推）。每提升一级，电压变为上一级的 **4 倍**。

### 1.2 完整电压等级表

| 等级序号 | 缩写 | 英文全称                | 中文名称 |  电压 (EU/t)  | 计算公式 |
| :------: | :--: | ----------------------- | -------- | :-----------: | :------: |
|    0     | ULV  | Ultra Low Voltage       | 超低压   |       8       |  8 × 4⁰  |
|    1     |  LV  | Low Voltage             | 低压     |      32       |  8 × 4¹  |
|    2     |  MV  | Medium Voltage          | 中压     |      128      |  8 × 4²  |
|    3     |  HV  | High Voltage            | 高压     |      512      |  8 × 4³  |
|    4     |  EV  | Extreme Voltage         | 超高压   |     2,048     |  8 × 4⁴  |
|    5     |  IV  | Insane Voltage          | 强导压   |     8,192     |  8 × 4⁵  |
|    6     | LuV  | Ludicrous Voltage       | 剧差压   |    32,768     |  8 × 4⁶  |
|    7     | ZPM  | Zero Point Module       | 零点压   |    131,072    |  8 × 4⁷  |
|    8     |  UV  | Ultimate Voltage        | 极限压   |    524,288    |  8 × 4⁸  |
|    9     | UHV  | Ultra High Voltage      | 极高压   |   2,097,152   |  8 × 4⁹  |
|    10    | UEV  | Ultra Extreme Voltage   | 超极限压 |   8,388,608   | 8 × 4¹⁰  |
|    11    | UIV  | Ultra Insane Voltage    | 极强导压 |  33,554,432   | 8 × 4¹¹  |
|    12    | UMV  | Ultra Ludicrous Voltage | 极剧差压 |  134,217,728  | 8 × 4¹²  |
|    13    | UXV  | Ultra Zero Point Module | 极上拓压 |  536,870,912  | 8 × 4¹³  |
|    14    | MAX  | Maximum Voltage         | 终压     | 2,147,483,640 | 2³¹ - 8  |

> **注意**：GTNH 的电压体系源自 GregTech 5（GT5u），与 GTCEu（社区版）不同。GTCEu 将 EV 改为 4,096 EU/t，而 GTNH 保持 EV=2,048 EU/t。

### 1.3 机器内部缓存

单方块电力机器内部缓存容量公式：

```
内部缓存 (EU) = 64 × 机器电压 (EU/t)
```

例如：LV 机器缓存 = 64 × 32 = 2,048 EU。

---

## 二、超频机制 (Overclocking)

### 2.1 基础概念

当机器运行配方的**电压等级高于配方要求的最低电压等级**时，会发生超频（Overclocking），使配方执行速度加快，但能耗相应增加。

### 2.2 超频种类与公式

#### 2.2.1 有损超频 (Lossy Overclock, 4/2)

- **默认超频方式**，绝大多数机器（包括所有单方块电力机器）使用
- 公式：**功率 ×4，时间 ×1/2**（每超频一次）
- 总耗电：**×2**（效率降低）

```
EU/t_new = EU/t_base × 4^n
Duration_new = Duration_base × (1/2)^n
TotalEU_new = TotalEU_base × 2^n
```

其中 `n` 为超频次数（机器等级与配方等级之差）。

#### 2.2.2 无损超频 (Lossless Overclock, 4/4)

- 公式：**功率 ×4，时间 ×1/4**（每超频一次）
- 总耗电：**不变**（保持高效）

```
EU/t_new = EU/t_base × 4^n
Duration_new = Duration_base × (1/4)^n
TotalEU_new = TotalEU_base
```

**始终使用无损超频的机器：**

- 大型化学反应釜（Large Chemical Reactor）
- 巨型化学反应釜（Mega Chemical Reactor）
- 质量发生器 CPU（Mass Fabricator CPU）
- 电路装配线（Circuit Assembly Line）
- 大型元素复制机（Large Element Replicator）
- 煮解池（Digester）
- 艾萨研磨机（IsaGrinder）
- 工业浮选机（Industrial Flotation Machine）
- 工业屠宰场（Industrial Slaughterhouse，到达 1tick 后转为并行）

**条件性无损超频的机器：**

- **工业高炉 (EBF)** / **巨型工业高炉**：根据温度超出量获得无损超频次数（见 §2.4）
- **工业合金炉**：线圈温度每高出配方要求 900K 获得一次无损超频
- **超维度等离子锻炉 (DTPF)**：放入超维校准矩阵连续运行 8 小时后开启无损超频
- **纳米锻炉**：配方等级低于机器等级时使用无损超频
- **核聚变反应堆**：MK1~MK3 为 2/2 无损，MK4~MK5 为 4/4 无损

#### 2.2.3 特殊 2/2 无损超频

- 公式：**功率 ×2，时间 ×1/2**
- 总耗电不变
- 使用场景：核聚变反应堆 MK1~MK3

#### 2.2.4 特殊超频

部分机器有独特的超频模式，例如：

- 进阶装配线：激光超频
- 鸿蒙之眼 (Eye of Harmony)：8/2 超频（功率 ×8，时间 ×1/2）

### 2.3 时间计算算法（关键实现细节）

GTNH 的超频时间计算需精确到游戏刻（Tick，1 tick = 0.05 秒），遵循以下步骤：

```
Step 1: 以浮点数加载配方原始耗时（tick数）
Step 2: 按浮点数计算超频折扣，得到实际耗时（浮点数）
Step 3: 向下取整（floor）作为最终耗时，始终有利于玩家
Step 4: 如果取整结果为 0，强制设为 1 tick（触发 1tOC）
```

> **向下取整带来的优势**：利用取整特性，在某些情况下可实现总能耗低于理论值，最理想情况可达到 **4/7 超频**（功率 ×4，时间降为 1/7）。

#### 算法伪代码

```
function calculateOverclock(baseTicks, baseEUt, machineTier, recipeTier):
    overclockCount = machineTier - recipeTier
    if overclockCount <= 0:
        return baseEUt, baseTicks

    // 有损超频（默认）
    actualEUt = baseEUt * (4 ^ overclockCount)
    actualTicks = baseTicks / (2 ^ overclockCount)

    // 如果是无损超频机器
    if isLossless(machineType):
        actualEUt = baseEUt * (4 ^ overclockCount)
        actualTicks = baseTicks / (4 ^ overclockCount)

    // 向下取整
    actualTicks = floor(actualTicks)

    // 1tOC 保护
    if actualTicks < 1:
        actualTicks = 1
        // 触发 1tOC 逻辑（见 §2.6）

    return actualEUt, actualTicks
```

### 2.4 低功率配方特殊规则

任何**配方实际功率低于 32 EU/t** 的配方，在超频计算时**强制视为 32 EU/t**（即 LV 级功率）：

```
if baseEUt < 32:
    effectiveEUt = 32  // 用于超频计算
```

> **ULV (1~8 EU/t)** 级功率不被视为标准电压等级，不参与超频和并行计算。

### 2.5 工业高炉炉温奖励（温度超频）

工业高炉（EBF）的温度机制是 GTNH 最复杂的超频系统之一。

#### 实际炉温公式

```
实际炉温 = 线圈基础温度 + (电压等级 - 2) × 100K
```

其中电压等级映射：MV=2, HV=3, EV=4, IV=5, LuV=6, ZPM=7, UV=8, UHV=9, UEV=10, UIV=11

#### 温度奖励规则

```
超出量 = 实际炉温 - 配方所需温度

每超出 900K:  能耗 × 0.95（乘法叠加，-5% 能耗）
每超出 1800K: 获得 1 次无损超频
```

- 奖励可叠加：多个 900K 区间多次触发减耗，多个 1800K 区间多次触发无损超频
- 保护气（氧气、氩气、氦气）会降低配方所需炉温

#### 完整 EBF 计算示例

```
条件：
  - HV 电压 + 镍铬合金线圈 (3601K)
  - 实际炉温 = 3601 + (3-2)×100 = 3701K
  - 玄钢锭配方：需求 1800K（有保护气），基础 120EU/t@MV，基础时间 50秒

计算：
  超出量 = 3701 - 1800 = 1901K
  减耗次数 = floor(1901 / 900) = 2 次 → ×0.95²
  无损超频次数 = floor(1901 / 1800) = 1 次

  功率 = 120 × 4¹(无损) × 0.95² = 433.2 EU/t
  时间 = 50 × (1/4)¹ = 12.5 秒
  总能耗 = 433.2 × (12.5 × 20) ≈ 108,300 EU
```

### 2.6 1tOC（到达 1 Tick 后的超频）

当超频后理论耗时小于 1 tick 时：

- 配方耗时固定为 **1 tick**
- 超频转化为**额外的并行倍数**
- 补偿因子（并行倍数）= `ceil(1 tick / 理论耗时浮点数)`

```
if theoreticalTicks < 1:
    actualTicks = 1
    parallelMultiplier = ceil(1.0 / theoreticalTicks)
    // 机器以并行模式运行 parallelMultiplier 份配方
```

---

## 三、并行处理机制 (Parallel Processing)

### 3.1 核心概念

**并行**（Parallelism）是指多方块机器同时处理多个相同配方副本的能力，与超频不同，它不改变配方本身的耗时，而是同时处理多份。

| 特性     | 并行                  | 超频               |
| -------- | --------------------- | ------------------ |
| 处理方式 | 同时运行 N 个配方副本 | 单个配方速度加快   |
| 能耗     | 线性增长              | 指数增长（×4/级）  |
| 产出     | N 份产出              | 1 份产出，时间缩短 |

### 3.2 并行数量计算公式

实际并行数受三个约束中的**最小值**决定：

```
ActualParallel = min(MaterialParallel, PowerParallel, MachineMaxParallel)
```

- **物料约束并行 (MaterialParallel)**：输入材料能支撑的配方数量
- **功率约束并行 (PowerParallel)**：
  ```
  PowerParallel = floor(额定功率 / (RecipeEU/t × OverclockMultiplier))
  ```
  其中 `OverclockMultiplier` 为超频后的 EU/t 倍率
- **机器最大并行 (MachineMaxParallel)**：机器自身的并行上限

### 3.3 巨型机器并行

巨型机器（如巨型工业高炉、巨型真空冷冻机等）的典型最大并行为 **256**（固定值）。

### 3.4 批处理模式 (Batch Mode)

批处理模式是 GTNH 2.7+ 引入的优化功能：

- 将多个配方合并为一个批次执行
- **不影响产物和效率**（与并行不同）
- 主要目的是减少每 tick 的运算次数，降低 TPS 负载
- 典型实现：在机器控制界面中设置批处理大小

### 3.5 处理阵列 (Processing Array) 公式

处理阵列是 GTNH 中经典的并行机器，其性能计算公式如下：

```
功率消耗 = 配方要求功率 × 90%
配方时间 = 原始时间 × (100 - (线圈等级 + 1) × 3) / 100
并行数   = 单方块机器数量 × 2 + 电压等级 × 4 + 线圈等级 × 4
```

---

## 四、机器类型 (Machine Types)

### 4.1 单方块电力机器 (Single Block Machines)

**共性特征：**

- 仅占 1 个方块体积
- **不可升级**，需整台替换为更高等级版本
- 使用 **4/2 有损超频**（除质量发生器为 2/2 无损外）
- **没有并行处理能力**
- 内部缓存：64 × 机器电压
- 最大输入电流：通常为 **2A**（热力离心机 4A，电弧炉 6A）
- 固定电压等级，输入超压会**立即爆炸**
- 淋雨有爆炸风险（每 tick 有 1/1000 概率触发判断）
- 大多数有从 LV 到 UMV 共 12 个电压等级版本

**典型单方块机器列表：**

- 研磨机、压缩机、离心机、洗矿厂、锻造锤、合金炉
- 压模机、切割机、线缆机、辊压机、电解机、电弧炉
- 化学反应釜、流体加热机、流体挤出机
- 热力离心机、搅拌机、萃取机、窑炉
- 组装机、电路组装机、打印机、扫描仪、复制机
- 质量发生器、世界加速器、微波能量发射机
- 泵、传送机、敌对生物驱逐器

### 4.2 多方块机器 (Multiblock Machines)

**共性特征：**

- 由**主机方块 + 结构方块 + 功能仓室**组成
- 使用**能源仓**（电力）或**蒸汽仓**（蒸汽）供能
- 升级可通过**更换能源仓**完成（无需拆除整台机器）
- 支持 **4/4 无损超频**（部分机器有条件）
- 拥有**并行处理能力**
- **必须搭建完整结构**才能使用
- 可使用**全息投影仪**预览和自动搭建
- **需要维护仓**，有 6 种维护故障（见 §5.5）
- 支持**双仓升压**：2 个同等级能源仓可处理高一级配方

### 4.3 多方块蒸汽机器

- LV 阶段解锁，7 种：大型蒸汽研磨机/压缩机/离心机/洗矿厂/锻造锤/搅拌机/合金炉
- 特性：125% 运行速度、62.5% 蒸汽消耗、最大并行 8、**不需要维护**

### 4.4 关键多方块机器解锁阶段

|   阶段   | 关键机器                                                                   |
| :------: | -------------------------------------------------------------------------- |
|  **HV**  | 工业高炉、真空冷冻机、聚爆压缩机、大型化学反应釜、蒸馏塔、工业熔炉、超净间 |
|  **EV**  | 工业粉碎机/离心机/筛选机/洗矿机、合金冶炼炉、石油裂化机、工业焦炉、采矿场  |
|  **IV**  | 大规模自动装配机、精密自动组装机、大型锅炉、处理阵列、细菌培养缸           |
| **LuV**  | 批量高炉/冷冻机、工业屠宰场、进阶装配线、PCB工厂、大型等离子涡轮           |
| **ZPM**  | 巨型工业高炉、纳米锻炉、有源变压器、聚变反应堆、大型分子装配室             |
|  **UV**  | 超维度等离子锻炉、压缩核聚变反应堆、量子计算机、太空电梯                   |
| **UHV+** | 太阳聚变异化器、鸿蒙之眼、诸神之锻炉                                       |

---

## 五、仓室系统 (Hatches/Buses)

### 5.1 仓室概述

仓室（Hatch/Bus）是组成多方块机器的核心组件，用于处理物品/流体/能量的输入输出，以及机器的维护和控制。所有功能性仓室均为 TileEntity 方块。

### 5.2 物品输入/输出总线 (Item Input/Output Bus)

|       类型       |        功能        |               容量说明                |
| :--------------: | :----------------: | :-----------------------------------: |
|     输入总线     |      物品输入      | ULV: 1组, LV: 4组, MV: 9组, HV+: 16组 |
|     输出总线     |      物品输出      |                 同上                  |
|   ME 输出总线    | 物品输出至 ME 网络 |        自动存入网络，内部缓存         |
|   ME 输入总线    |      物品输入      |        支持 16 种物品自动输入         |
| 高级 ME 输入总线 |      物品输入      |      支持自动拉取 (auto-pulling)      |

### 5.3 流体输入/输出仓 (Fluid Input/Output Hatch)

|   类型    |     功能      |                   容量说明                    |
| :-------: | :-----------: | :-------------------------------------------: |
|  输入仓   |   流体输入    | 容量 = 8000 × 2^tier (mL)，默认只能装一种流体 |
|  输出仓   |   流体输出    |                     同上                      |
| 四合一仓  |   流体 I/O    |                可容纳多种流体                 |
| ME 输出仓 | 流体输出至 ME |                内部缓存 128kL                 |
| ME 输入仓 |   流体输入    |            支持 16 种流体自动输入             |

### 5.4 能量仓与动力仓

**能量仓 (Energy Hatch)：**

- 用于向机器输入电力
- 基础型：最高接收 **2A**
- 高电流型：**4A、16A、64A** 版本
- 有无线能量仓版本

**动力仓 (Dynamo Hatch)：**

- 用于从发电机/主动变压器输出电力
- 基础型：输出 **1A**
- 高电流型：**4A、16A、64A** 版本
- 有无线版本

### 5.5 维护仓 (Maintenance Hatch)

几乎所有多方块机器都需要维护仓。

**六种维护故障：**

|                   故障                   |          修复工具           |
| :--------------------------------------: | :-------------------------: |
|         管道松动 (Pipe is loose)         |        扳手 (Wrench)        |
|       螺丝松动 (Screws are loose)        |    螺丝刀 (Screwdriver)     |
|      卡住东西 (Something is stuck)       |   橡胶锤 (Rubber Mallet)    |
|      铁板弯曲 (Platings are dented)      |        锤子 (Hammer)        |
|     电路烧毁 (Circuitry burned out)      | 烙铁 + 焊锡 (Iron + Solder) |
| 有多余的东西 (That doesn't belong there) |       撬棍 (Crowbar)        |

- 每个故障存在时：加工机器**能耗 +10%**，发电机**发电效率 -10%**
- 6 个故障全部出现：机器**直接停机**
- 故障发生间隔：平均每 **300,000 秒**（约 83 小时）随机产生一次

**维护仓进阶版本：**

- **自动维护仓**：放入 4 个 duct tape、2 个润滑剂单元、4 个钢螺丝、2 个 HV 电路板后自动修复
- **自动胶带维护仓**：永久免除维护问题

### 5.6 仓室 1t 输出/输入特性

- **1t 输出**：GT 仓室会尝试在 **1 tick 内**将全部库存输出，如果没有接收容器则不输出
- **1t 输入**：适用于每 tick 结算一次的特殊配方（如大型蒸汽涡轮）
- **ME 总线/仓**：没有 1t 特性，先将产物存入内部缓存，约 1s 后再存入 ME 网络

---

## 六、电力系统基础 (Electricity System)

### 6.1 核心概念

|  现实概念   |                   GTNH 对应                    |
| :---------: | :--------------------------------------------: |
|  电压 (V)   |    每个能量包携带的 EU 量，1V = 1 EU/能量包    |
|  电流 (A)   | 单位时间内传输的能量包数量，1A = 1 能量包/tick |
| 功率 (EU/t) |            P = U × I，即电压 × 电流            |

### 6.2 过压与爆炸

- **机器过压**：输入超过机器最大输入电压的能量包 → **立即爆炸**
- **导线过流**：导线承载的电流超过最大电流 → **烧毁**（被火焰方块替代）
- **雨水与机器**：机器暴露在雨水中可能起火爆炸；未绝缘导线在雨水中也可能起火

### 6.3 变压器

| 模式 |   输入    |   输出    |          用途           |
| :--: | :-------: | :-------: | :---------------------: |
| 降压 | 高电压 4A | 低电压 1A | 高→低电压转换，电流增加 |
| 升压 | 低电压 1A | 高电压 4A | 低→高电压转换，电流减少 |

**有源变压器（TecTech 多方块）：**

- 可在任意电压/电流之间转换
- 仅 **0.004%** 损耗
- 不会爆炸（2.7.0+ 版本）

### 6.4 导线参数

导线有三个关键参数：

1. **最大电压**：超过则烧毁
2. **最大电流**：超过则烧毁
3. **线损** (V/m·A)：每米每安培的电压损失

导线粗细变种：1x、2x、4x、8x、12x、16x（倍率越大，基础最大电流越大）

**关键规则**：

- 电流是可叠加量，某格导线承载的电流是所有流经它的电流之和
- 导线是否烧毁取决于所有流经它的能量包中**电压最高者**

### 6.5 常见导线示例

|     材料     | 最大电压  | 单位最大电流 |      线损       |
| :----------: | :-------: | :----------: | :-------------: |
|    锡线缆    | 32V (LV)  |      1A      |     1 V/m·A     |
|  退火铜线缆  | 128V (MV) |      1A      |     1 V/m·A     |
| 红石合金线缆 | 32V (LV)  |      1A      | 0 V/m·A（超导） |
|    金线缆    | 512V (HV) |      3A      |     2 V/m·A     |
|    银线缆    | 512V (HV) |      1A      |     1 V/m·A     |

---

## 七、配方系统 (Recipe Mechanics)

### 7.1 配方基础属性

每个 GT 配方包含以下核心参数：

|           参数           |             说明             |         示例         |
| :----------------------: | :--------------------------: | :------------------: |
|   基础功率 (Base EU/t)   |   配方在标准电压等级的能耗   |     30 EU/t (LV)     |
| 基础时间 (Base Duration) | 配方在标准电压等级的执行时间 |   20 秒 (400 tick)   |
|       要求电压等级       |      配方的最低运行电压      |       LV (32V)       |
|    总耗电 (Total EU)     |       配方消耗的总能量       | baseEU/t × baseTicks |

### 7.2 配方电压等级映射

每个配方在数据中会被分配一个基本电压等级（例如 LV 配方的基准 EU/t 可能为 30），当机器等级高于配方等级时触发超频。

配方的最优电压通常为：

```
RecipeOptimalVoltage = baseEU/t (四舍五入到最近的电压等级)
```

### 7.3 特殊配方条件

一些配方有特殊条件要求：

|     条件类型     |          说明           |                影响                |
| :--------------: | :---------------------: | :--------------------------------: |
|     线圈温度     |    配方要求最低炉温     | 温度不足无法运行，温度过高触发奖励 |
|      保护气      |  需要特定气体作为保护   |  氧气降低温需，氩气/氦气效果更好   |
| 电路板 (Circuit) | 需要特定数据棒/电路配置 |      不同配方使用不同电路配置      |
|     管道类型     |  某些配方要求特定管道   |          影响流体槽的使用          |
|      洁净度      | 超净间要求特定洁净等级  |         影响芯片制造类配方         |
|     环境条件     |  特定维度/生物群系要求  |           如太空/地狱等            |

### 7.4 线圈方块温度表

线圈方块用于工业高炉、合金炉等多方块机器，其温度值如下：

| 等级 | 线圈方块                             | 基础温度 (K) | 解锁阶段 |
| :--: | :----------------------------------- | :----------: | :------: |
|  1   | 白铜线圈 (Cupronickel)               |     1801     |    LV    |
|  2   | 坎塔尔合金线圈 (Kanthal)             |     2701     |    MV    |
|  3   | 镍铬合金线圈 (Nichrome)              |     3601     |    HV    |
|  4   | 钛铂钒合金线圈 (TPV)                 |     4501     |    EV    |
|  5   | 高速钢-G 线圈 (HSS-G)                |     5401     |    IV    |
|  6   | 高速钢-S 线圈 (HSS-S)                |     6301     |    IV    |
|  7   | 硅岩线圈 (Naquadah)                  |     7201     |   LuV    |
|  8   | 硅岩合金线圈 (Naquadah Alloy)        |     8101     |   LuV    |
|  9   | 三元金属线圈 (Trinium)               |     9001     |   ZPM    |
|  10  | 通流琥珀金线圈 (Awakened Draconium)  |     9901     |   ZPM    |
|  11  | 觉醒龙锭线圈 (Awakened Dragon Blood) |    10801     |    UV    |
|  12  | 无尽线圈 (Infinity)                  |    11701     |   UHV    |
|  13  | 海珀珍线圈 (Hypogen)                 |    12601     |   UIV    |
|  14  | 永恒线圈 (Eternal)                   |    13501     |   UIV    |

### 7.5 常见配方的温度要求示例

|    材料    |   最低炉温    |  最低线圈   | 保护气 |
| :--------: | :-----------: | :---------: | :----: |
|   不锈钢   |     1800K     |   白铜(1)   |  可选  |
|    玄钢    | 1800K / 2200K |   白铜(1)   |  可选  |
|     钛     |    ~3000K     |  坎塔尔(2)  |   是   |
|    钨钢    |     4000K     |   TPV(4)    |   否   |
|  铱锇合金  |     4500K     |   TPV(4)    |   是   |
|    光素    |     5400K     |  HSS-G(5)   |   是   |
|  对立合金  |     7400K     | NA Alloy(8) |   是   |
|   暗影铁   |     8400K     | Trinium(9)  |  可选  |
| 通流琥珀金 |     9000K     | Trinium(9)  |   是   |

---

## 八、并行与超频的综合计算流程

对于多方块机器，配方的完整执行流程如下：

```
Step 1: 确定配方基础参数 (baseEU/t, baseTicks, recipeTier)
Step 2: 确定机器状态（电压等级、线圈温度、安装的能源仓等）
Step 3: 判断是否升压（2个同等级能源仓 → 处理高一级配方）
Step 4: 计算超频
  a. 计算超频次数：machineTier - recipeTier
  b. 确定超频类型（有损/无损/条件无损）
  c. 计算温度奖励（如适用）
  d. 计算实际 EU/t 和实际 Ticks（浮点数）
  e. 向下取整 ticks → 整数
  f. 如果 < 1 tick，触发 1tOC
Step 5: 计算并行
  a. 物料约束并行
  b. 功率约束并行 = floor(额定功率 / 超频后 EU/t)
  c. 机器最大并行
  d. 实际并行 = min(三者)
Step 6: 最终功率 = 超频后EU/t × 实际并行数
Step 7: 每秒产出 = 实际并行数 × (20 ticks / 最终ticks) × 单份产出
```

---

## 九、汇总公式表（计算器核心算法）

### 9.1 电压计算

```
V(tier) = 8 × 4^tier          // tier ≥ 0
tier(V) = log₄(V / 8)          // 反推等级
```

### 9.2 有损超频

```
EU/t_new = baseEU/t × 4^n
Ticks_new = floor(baseTicks / 2^n)
TotalEU_new = baseEU/t × baseTicks × 2^n
```

### 9.3 无损超频

```
EU/t_new = baseEU/t × 4^n
Ticks_new = floor(baseTicks / 4^n)
TotalEU_new = baseEU/t × baseTicks
```

### 9.4 低功率配方修正

```
effectiveEU/t = max(baseEU/t, 32)
```

### 9.5 1tOC

```
if Ticks_new < 1:
    Ticks_new = 1
    parallelBonus = ceil(1.0 / theoreticalTicks_float)
```

### 9.6 EBF 温度奖励

```
actualTemp = coilBaseTemp + (machineTier - 2) × 100
excessTemp = actualTemp - recipeRequiredTemp
powerDiscounts = floor(excessTemp / 900)      // ×0.95^powerDiscounts
losslessOC    = floor(excessTemp / 1800)       // 无损超频次数
```

### 9.7 并行约束

```
actualParallel = min(materialCount, floor(ratedPower / recipeEU/t), machineMaxParallel)
```

### 9.8 总产率

```
recipesPerSecond = actualParallel × (20 / recipeTicks)
```

---

## 参考文献

- [GTNH 中文维基 - 电压等级](https://gtnh.huijiwiki.com/wiki/%E7%94%B5%E5%8E%8B%E7%AD%89%E7%BA%A7)
- [GTNH 中文维基 - 升压、超频与并行](https://gtnh.huijiwiki.com/wiki/%E5%8D%87%E5%8E%8B%E3%80%81%E8%B6%85%E9%A2%91%E4%B8%8E%E5%B9%B6%E8%A1%8C)
- [GTNH 中文维基 - 电力](https://gtnh.huijiwiki.com/p/149)
- [GTNH 中文维基 - 仓室](https://gtnh.huijiwiki.com/wiki/%E4%BB%93%E5%AE%A4)
- [GTNH 中文维基 - 工业高炉](https://gtnh.huijiwiki.com/wiki/%E5%B7%A5%E4%B8%9A%E9%AB%98%E7%82%89)
- [GTNH 中文维基 - 机器](https://gtnh.huijiwiki.com/index.php?curid=769)
- [GTNH 中文维基 - 单方块机器](https://gtnh.huijiwiki.com/wiki/%E5%8D%95%E6%96%B9%E5%9D%97%E6%9C%BA%E5%99%A8)
- [GTNH 中文维基 - 多方块机器](https://gtnh.huijiwiki.com/wiki/%E5%A4%9A%E6%96%B9%E5%9D%97%E6%9C%BA%E5%99%A8)
- [GTNH 中文维基 - 线圈方块](https://gtnh.huijiwiki.com/index.php?curid=59787)
- [GTNH 中文维基 - 多方块机器功能性仓室最大可用数量参考](https://gtnh.huijiwiki.com/wiki/%E5%A4%9A%E6%96%B9%E5%9D%97%E6%9C%BA%E5%99%A8%E5%8A%9F%E8%83%BD%E6%80%A7%E4%BB%93%E5%AE%A4%E6%9C%80%E5%A4%A7%E5%8F%AF%E7%94%A8%E6%95%B0%E9%87%8F%E5%8F%82%E8%80%83)
- [GTNH 英文维基 (Official Wiki)](https://wiki.gtnewhorizons.com/)
- [GregTech 5/Electricity - FTB Wiki](https://ftb.fandom.com/wiki/GregTech_5/Electricity)
- [GTNH GitHub Issues](https://github.com/GTNewHorizons/GT-New-Horizons-Modpack/issues)

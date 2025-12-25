# DemoOceanTwin - 船舶运动仿真项目

基于UE5的船舶AIS轨迹回放系统，使用真实船舶数据实现运动仿真。

## 📋 项目信息

- **引擎版本**: Unreal Engine 5.6
- **编程语言**: C++ + Blueprint
- **插件依赖**:
  - Oceanology Legacy（海洋水体）
  - CesiumForUnreal（可选，未使用）

## 🎯 功能特性

### 当前功能（v1.3）

#### 船舶轨迹回放

- ✅ 基于真实AIS数据的船舶轨迹回放
- ✅ 经纬度坐标自动转换为平面坐标系统
- ✅ 平滑插值运动（时间轴线性插值）
- ✅ 可调节播放速度（0.1x - 10x）
- ✅ 实时显示播放进度
- ✅ 支持自定义海平面高度

#### 自定义Pawn控制器

- ✅ CustomPawn - 基于DefaultPawn的自由飞行控制器
- ✅ **即时响应移动** - 无惯性，按下立即移动，松开立即停止
- ✅ Shift加速功能（可调速度倍率）
- ✅ 可在编辑器中调整移动速度和加速倍率
- ✅ WASD移动 + 鼠标视角控制
- ✅ QE/Space/Ctrl 上下移动
- ✅ 精确控制 - 适合微调位置和观察细节

### 开发中功能（v2.0规划）

#### 🔥 Cesium全球坐标系统

- 🔄 支持Cesium球形地球坐标系统
- 🔄 解决Cesium与Oceanology水体的集成问题
- 🔄 全球范围船舶数据支持

#### 🔥 船舶交互系统

- 🔄 鼠标点击选中船舶
- 🔄 显示船舶详细信息（MMSI, SOG, COG, Heading等）
- 🔄 实时更新运动数据
- 🔄 选中船舶高亮显示

#### 🔥 多船管理系统

- 🔄 同时管理多条船舶轨迹
- 🔄 批量加载CSV数据
- 🔄 船舶列表UI
- 🔄 性能优化（视距裁剪、对象池）

## 🏗️ 项目结构

```
DemoOceanTwin/
├── Source/DemoOceanTwin/
│   ├── ShipController.h/cpp         # 单船运动控制器（核心逻辑）
│   ├── MultiShipController.h/cpp    # 多船管理控制器（开发中，暂停）
│   ├── ShipTrackData.h              # 船舶轨迹数据结构体
│   ├── CustomPawn.h/cpp             # 自定义Pawn控制器（带加速功能）
│   └── OceanGameMode.h/cpp          # 游戏模式（设置默认Pawn）
├── Content/
│   └── Data/
│       ├── DT_ShipTrack.uasset              # 船舶205689000数据表格
│       └── DT_ShipTrack_210204000.uasset    # 船舶210204000数据表格（可选）
├── Config/
│   └── DefaultInput.ini             # 输入配置（Shift加速绑定）
└── tmp/
    ├── aisdk-2025-11-18.csv         # 原始AIS数据（2.59GB）
    ├── 205689000.csv                # 处理后的船舶205689000数据（5312条）
    ├── 210204000.csv                # 处理后的船舶210204000数据（825条）
    └── process_ship_data.py         # Python数据处理脚本
```

## 📊 数据格式

CSV数据包含以下字段：

- `MMSI`: 船舶识别码（Maritime Mobile Service Identity）**[v2.0新增]**
- `Time`: 时间（HH:MM:SS）
- `TimeInSeconds`: 时间戳（秒）
- `Latitude`: 纬度（度）
- `Longitude`: 经度（度）
- `SOG`: 对地速度（节，Speed Over Ground）
- `COG`: 对地航向（度，Course Over Ground）
- `Heading`: 船首向（度，船头指向）

## 🔧 数据处理

### 从大型AIS文件提取船舶数据

如果你有原始AIS数据文件（如 `aisdk-2025-11-18.csv`），可以使用提供的 Python 脚本提取特定船舶的数据：

```bash
# 1. 将原始AIS CSV文件放在 tmp/ 目录
# 2. 编辑 process_ship_data.py，修改 MMSI 列表
# 3. 运行脚本
cd tmp
python process_ship_data.py
```

**脚本功能**:

- ✅ 从2GB+文件中快速提取特定船舶数据
- ✅ 自动数据清洗：去重、验证、过滤异常值
- ✅ 时间过滤：跳过早晨静止时段（默认10:00之前）
- ✅ 格式转换：生成 UE DataTable 兼容格式

**处理示例**:

```
输入: aisdk-2025-11-18.csv (2.59GB, 1530万行)
输出: 205689000.csv (5312条记录, 10:00-23:59)
      210204000.csv (825条记录, 10:00-16:03)
处理时间: ~2分钟
```

## 🚀 快速开始

### 1. 编译项目

```bash
# 关闭UE编辑器
# 在Visual Studio中打开 DemoOceanTwin.sln
# 按 Ctrl+Shift+B 编译
```

### 2. 创建数据表格（如果没有）

1. Content Browser → Content → Data
2. 右键 → Miscellaneous → Data Table
3. 选择 Row Structure: `ShipTrackData`
4. 命名为 `DT_ShipTrack`
5. 打开后点击 Import，选择 CSV 文件

### 3. 配置Pawn控制器

#### 方式A：手动放置（推荐，可单独配置参数）

1. 在场景中拖拽一个 **CustomPawn** Actor
2. 选中CustomPawn，在Details面板配置：
   - **Auto Possess Player** = Player 0
   - **Base Movement Speed** = 2000（或其他值）
   - **Speed Boost Multiplier** = 5.0（或其他值）
3. World Settings中：
   - **GameMode Override** = None

#### 方式B：通过GameMode生成

1. World Settings中：
   - **GameMode Override** = OceanGameMode
   - **默认Pawn类** = 自动锁定为CustomPawn

### 4. 配置船舶轨迹（可选）

1. 在场景中添加 `ShipController` Actor
2. 添加船舶模型（Mobility 必须设为 Movable）
3. 选中 ShipController，在 Details 面板配置：
   - **Ship Actor**: 选择船舶模型
   - **Ship Track Data Table**: 选择数据表格
   - **Playback Speed**: 建议 5.0-10.0（加速测试）
   - **Sea Level Height**: 默认 1000cm（根据地图调整）

### 5. 运行测试

点击 Play，船舶会自动沿轨迹运动。

查看 Output Log 确认：

```
LogTemp: Warning: Loaded 500 track points. Origin: Lat=55.299012, Lon=10.808425
LogTemp: Warning: Ship track loaded with 500 points. Auto-starting playback.
```

## 🔧 核心参数说明

### ShipController 参数

| 参数                    | 说明         | 默认值        |
| --------------------- | ---------- | ---------- |
| Ship Actor            | 要控制的船舶模型   | null       |
| Ship Track Data Table | 轨迹数据表格     | null       |
| Playback Speed        | 播放速度倍率     | 1.0        |
| Sea Level Height      | 海平面Z高度（cm） | 1000.0     |
| Coordinate Scale      | 坐标缩放系数     | 10000000.0 |

### CustomPawn 参数

| 参数                     | 说明           | 默认值    | 范围        |
| ---------------------- | ------------ | ------ | --------- |
| Base Movement Speed    | 基础移动速度（cm/s） | 2000.0 | 100-10000 |
| Speed Boost Multiplier | 加速倍率（Shift）  | 5.0    | 1.0-20.0  |

**移动特性**:

- **即时响应**: 加速度和减速度设置为超高值（100000），实现无惯性移动
- **精确控制**: 按下立即达到设定速度，松开立即停止，无滑行
- **适用场景**: 需要精确定位、微调视角、快速切换观察点

#### CustomPawn 按键绑定

| 按键                       | 功能        |
| ------------------------ | --------- |
| **WASD** / 方向键           | 前后左右移动    |
| **Space** / **E**        | 上升        |
| **Ctrl** / **Q** / **C** | 下降        |
| **鼠标移动**                 | 旋转视角      |
| **Shift**                | 加速（速度×倍率） |

### 运动坐标系

```
UE坐标系映射：
- X轴 = 北方（Latitude增加方向）
- Y轴 = 东方（Longitude增加方向）
- Z轴 = 高度（固定为Sea Level Height）

计算公式：
X = (Lat - 起点Lat) × 111320m × 100 cm
Y = (Lon - 起点Lon) × 111320m × cos(起点Lat) × 100 cm
Z = SeaLevelHeight
```

### 旋转逻辑（船舶）

- **Yaw（航向）**: 直接使用CSV中的Heading值
- **Pitch**: 0
- **Roll**: 0

### CustomPawn 移动逻辑

**即时响应模式**:

```
按下 W/A/S/D → 立即以设定速度移动（无加速过程）
松开按键 → 立即停止（无滑行）
按下 Shift → 立即切换到加速速度
松开 Shift → 立即恢复基础速度

实现: Acceleration = 100000, Deceleration = 100000
对比默认值: Acceleration = 4000, Deceleration = 8000
```

## 🛠️ 开发工作流

### Live Coding（快速迭代）

```bash
1. 修改代码
2. UE编辑器中按 Ctrl+Alt+F11
3. 立即测试
```

⚠️ **注意**: Live Coding是临时patch，重启编辑器后失效！

### 完整编译（永久生效）

```bash
1. 关闭UE编辑器
2. Visual Studio中按 Ctrl+Shift+B
3. 重新打开UE编辑器
```

## 📝 蓝图调用

ShipController提供了蓝图可调用函数：

```cpp
// 切换播放/暂停
void TogglePlayback();

// 重置到起点
void ResetPlayback();
```

## 📚 技术架构

### 数据流

```
CSV文件
  ↓
UE DataTable (FShipTrackData)
  ↓
ShipController::LoadTrackData()
  ↓
TArray<FShipTrackData> TrackData
  ↓
Tick: UpdateShipTransform()
  ↓
插值计算 → SetActorLocation/Rotation
```

### 关键类

1. **FShipTrackData** (ShipTrackData.h)
   
   - 数据结构体，继承自FTableRowBase
   - 与CSV字段一一对应

2. **AShipController** (ShipController.h/cpp)
   
   - 继承自AActor
   - 负责加载数据、计算位置、更新船舶

3. **ACustomPawn** (CustomPawn.h/cpp)
   
   - 继承自ADefaultPawn
   - **即时响应移动系统** - 超高加速度/减速度（100000），无惯性
   - Shift加速功能（按下立即加速，松开立即恢复）
   - 可在编辑器中调整移动速度和加速倍率
   - 适合精确控制和快速切换视角

4. **AOceanGameMode** (OceanGameMode.h/cpp)
   
   - 继承自AGameModeBase
   - 设置CustomPawn为默认Pawn类

5. **AMultiShipController** (MultiShipController.h/cpp) - 🚧 暂停开发
   
   - 用于同时管理多条船舶轨迹
   - 使用 TArray<FShipConfig> 存储多船配置
   - **已知问题**: 远距离船只使用独立坐标原点会导致重叠显示
   - **暂停原因**: 需要先实现统一坐标系统或场景分割方案

## 🔄 后续扩展方向

### 🎯 当前开发重点（2025-12-25会议确定）

#### 1. 解决Cesium全球坐标与平面水体的冲突问题 【高优先级】

- **挑战**: Cesium球形地球 vs Oceanology平面水体
- **目标**: 支持大范围船舶数据（全球范围），同时保持高质量水体效果
- **技术方案探索**:
  - [ ] 方案A: Cesium Georeference + Oceanology局部水体
  - [ ] 方案B: 限制水体渲染范围（仅在船舶周围）
  - [ ] 方案C: 评估Cesium水体效果，考虑替换方案
- **关键任务**:
  - [ ] 实现全球经纬度坐标转换系统
  - [ ] 处理水体高度与Cesium地形对齐
  - [ ] 测试多海域船舶数据
  - [ ] 优化Cesium瓦片加载性能

#### 2. 船舶交互与信息显示 【高优先级】

- **用户交互**:
  - [ ] 实现船舶点击检测（鼠标点击拾取）
  - [ ] 选中船舶高亮显示（Outline效果或Material变化）
- **信息面板UI**:
  - [ ] 创建Widget UI显示船舶详细信息
  - [ ] 显示MMSI（船舶识别码）
  - [ ] 显示SOG（对地速度，节）
  - [ ] 显示COG（对地航向，度）
  - [ ] 显示Heading（船首向，度）
  - [ ] 可选：时间、经纬度、船名、船型等
- **交互逻辑**:
  - [ ] 点击船舶弹出信息面板
  - [ ] 点击空白处关闭面板
  - [ ] 实时更新船舶运动数据
  - [ ] 可选：相机跟随选中船舶

#### 3. 多条船舶管理系统 【高优先级】

- **核心功能**:
  
  - [~] MultiShipController基础框架（已完成，需改进）
  
  - [ ] 解决坐标系统问题（统一全局原点）
  
  - [ ] 批量加载多个MMSI的CSV数据
  
  - [ ] 船舶Actor池化（对象池模式）
  
  - [ ] 视距裁剪（只渲染可见范围船舶）

- **数据管理**:
  
  - [ ] 支持动态加载/卸载轨迹数据
  - [ ] 数据表格索引系统
  - [ ] 内存优化（按需加载）

- **调试工具**:
  
  - [ ] 船舶列表UI（显示所有船舶状态）
  - [ ] 快速定位/聚焦功能
  - [ ] 性能监控（帧率、内存、船舶数量）

# 

## 📄 许可

项目基于 UE5 标准许可。

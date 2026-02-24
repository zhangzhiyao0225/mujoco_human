# MuJoCo仿真桥接节点使用说明

## 概述

`mujoco_simulation_bridge` 是一个独立的仿真桥接节点，负责在MuJoCo仿真（ROS2）和控制框架（DDS）之间进行数据转换。

## 架构

```
┌─────────────────┐         DDS          ┌──────────────────────┐
│  MuJoCo仿真节点  │ ◄──── joint_states ──┤                      │
│  (ROS2)         │ ◄──── imu_data     ──┤  mujoco_simulation   │
│                 │                       │  _bridge             │
│                 │ ───── actuators_cmds ─►  (ROS2 ↔ DDS)       │
└─────────────────┘                       └──────────────────────┘
                                                  │
                                                  │ DDS
                                                  │
┌─────────────────┐         DDS          ┌───────▼───────────────┐
│  控制节点        │ ◄──── RobotData   ───┤                      │
│  (RobotControl  │                       │  RobotControlModule  │
│   Module)       │ ───── RobotControl ──►                      │
│                 │       Command         └──────────────────────┘
└─────────────────┘
```

## 数据流

### 从仿真到控制节点（ROS2 → DDS）
1. MuJoCo节点发布 `joint_states` 和 `imu_data`（ROS2话题）
2. 仿真桥接节点订阅这些话题
3. 转换为 `RobotData` 格式
4. 通过DDS发布到 `RobotDataTopic`
5. 控制节点订阅并处理

### 从控制节点到仿真（DDS → ROS2）
1. 控制节点生成 `RobotControlCommand`（DDS）
2. 发布到 `RobotControlCommandTopic`
3. 仿真桥接节点订阅该话题
4. 转换为 `ActuatorCmds` 格式
5. 通过ROS2发布到 `actuators_cmds` 话题
6. MuJoCo节点订阅并应用控制命令

## 编译

### 前置条件
1. 确保已编译安装 `custom_msgs` ROS2包：
   ```bash
   cd src/mj/src/custom_msgs
   colcon build
   source install/setup.bash
   ```

2. 确保已安装ROS2 Humble和相关依赖

### 编译仿真桥接节点
```bash
cd /path/to/robot-dog-control
mkdir -p build && cd build
cmake ..
make mujoco_simulation_bridge
```

## 运行

### 1. 启动MuJoCo仿真节点
```bash
# 在一个终端中
cd src/mj/src/mujoco_node
source install/setup.bash
ros2 run mujoco_node mujoco_node
```

### 2. 启动仿真桥接节点
```bash
# 在另一个终端中
cd /path/to/robot-dog-control
source src/mj/src/custom_msgs/install/setup.bash  # 如果custom_msgs需要source
./bin/mujoco_simulation_bridge
```

### 3. 启动控制节点
```bash
# 在第三个终端中
./bin/RobotControl_Dog
```

## 配置

关节名称映射在 `config/simulation/joint_mapping.yaml` 中配置，或者在主程序中硬编码。

默认映射（galileo_mini模型）：
- FL_hip_joint → 电机索引 0
- FL_thigh_joint → 电机索引 1
- FL_calf_joint → 电机索引 2
- FR_hip_joint → 电机索引 3
- FR_thigh_joint → 电机索引 4
- FR_calf_joint → 电机索引 5
- RR_hip_joint → 电机索引 6
- RR_thigh_joint → 电机索引 7
- RR_calf_joint → 电机索引 8
- RL_hip_joint → 电机索引 9
- RL_thigh_joint → 电机索引 10
- RL_calf_joint → 电机索引 11

## ROS2话题

### 订阅
- `/joint_states` (sensor_msgs/msg/JointState) - 关节状态
- `/imu_data` (sensor_msgs/msg/Imu) - IMU数据

### 发布
- `/actuators_cmds` (custom_msgs/msg/ActuatorCmds) - 执行器命令

## DDS话题

### 订阅
- `RobotControlCommandTopic` (RobotControlCommand) - 控制命令

### 发布
- `RobotDataTopic` (RobotData) - 机器人状态数据

## 注意事项

1. **与硬件节点二选一**：仿真桥接节点和硬件接口节点不能同时运行，因为它们使用相同的DDS话题。

2. **关节名称匹配**：确保mujoco模型中的关节名称与映射配置中的名称一致。

3. **执行器名称**：mujoco中的执行器名称通常与关节名称相同，但需要根据实际模型确认。

4. **数据频率**：仿真桥接节点以500Hz频率发布RobotData，确保控制节点能够及时接收数据。

## 故障排除

1. **找不到custom_msgs**：
   - 确保已编译安装custom_msgs包
   - 检查CMakeLists.txt中的include路径

2. **DDS连接失败**：
   - 检查DDS域ID是否一致（默认使用域0和1）
   - 确保控制节点和桥接节点使用相同的DDS配置

3. **关节数据不更新**：
   - 检查ROS2话题是否正确发布
   - 使用 `ros2 topic echo /joint_states` 验证数据流


# 仿真系统启动说明

## 快速启动

### 方法1：使用启动脚本（推荐）

在三个不同的终端中分别运行：

```bash
# 终端1 - 启动 MuJoCo 仿真节点
./scripts/start_simulation.sh mujoco

# 终端2 - 启动仿真桥接节点
./scripts/start_simulation.sh bridge

# 终端3 - 启动控制节点
./scripts/start_simulation.sh control
```

### 方法2：手动启动

#### 终端1：启动 MuJoCo 仿真节点

```bash
cd src/mj/src/mujoco_node

# 如果custom_msgs未编译，先编译：
# cd ../custom_msgs
# colcon build
# source install/setup.bash

# 启动MuJoCo节点
source install/setup.bash  # 如果custom_msgs已编译
source /opt/ros/humble/setup.bash
ros2 run mujoco_node mujoco_node
```

#### 终端2：启动仿真桥接节点

```bash
cd /path/to/robot-dog-control

# Source ROS2环境
source /opt/ros/humble/setup.bash

# Source custom_msgs（如果已编译）
source src/mj/src/custom_msgs/install/setup.bash

# 启动桥接节点
./bin/mujoco_simulation_bridge
```

#### 终端3：启动控制节点

```bash
cd /path/to/robot-dog-control

# 启动控制节点
./bin/RobotControl_Dog
```

## 启动顺序

**重要：必须按照以下顺序启动！**

1. **首先启动 MuJoCo 节点** - 这是仿真环境，需要先运行
2. **然后启动桥接节点** - 连接仿真和控制节点
3. **最后启动控制节点** - 开始控制逻辑

## 验证节点是否正常运行

### 检查 MuJoCo 节点

```bash
# 检查ROS2话题
ros2 topic list
# 应该看到：/joint_states, /imu_data, /actuators_cmds, /mujoco_msg

# 查看关节状态
ros2 topic echo /joint_states

# 查看IMU数据
ros2 topic echo /imu_data
```

### 检查桥接节点

```bash
# 检查ROS2话题
ros2 topic list
# 应该看到：/actuators_cmds（发布）

# 查看发布的执行器命令
ros2 topic echo /actuators_cmds
```

### 检查控制节点

查看控制节点的日志输出，应该看到：
- 状态机初始化信息
- 关节数据接收信息
- 控制命令发送信息

## 常见问题

### 1. 找不到 custom_msgs

**错误信息：**
```
fatal error: custom_msgs/msg/actuator_cmds.hpp: No such file or directory
```

**解决方法：**
```bash
cd src/mj/src/custom_msgs
colcon build
source install/setup.bash
```

### 2. DDS连接失败

**现象：** 控制节点收不到数据或桥接节点收不到命令

**解决方法：**
- 确保三个节点都在运行
- 检查DDS域ID是否一致（默认使用域0和1）
- 查看节点日志中的错误信息

### 3. 关节数据不更新

**检查步骤：**
```bash
# 1. 检查MuJoCo节点是否在发布数据
ros2 topic hz /joint_states

# 2. 检查桥接节点是否收到数据
# 查看桥接节点的日志输出

# 3. 检查控制节点是否收到DDS数据
# 查看控制节点的日志输出
```

### 4. 执行器命令不生效

**检查步骤：**
```bash
# 1. 检查控制节点是否在发送命令
# 查看控制节点日志

# 2. 检查桥接节点是否收到DDS命令
# 查看桥接节点日志

# 3. 检查MuJoCo节点是否收到ROS2命令
ros2 topic echo /actuators_cmds
```

## 停止节点

按 `Ctrl+C` 停止各个节点。建议按以下顺序停止：
1. 先停止控制节点
2. 然后停止桥接节点
3. 最后停止MuJoCo节点

## 调试技巧

### 查看所有ROS2话题
```bash
ros2 topic list
```

### 查看话题数据
```bash
ros2 topic echo /joint_states
ros2 topic echo /imu_data
ros2 topic echo /actuators_cmds
```

### 查看话题频率
```bash
ros2 topic hz /joint_states
ros2 topic hz /imu_data
```

### 查看节点信息
```bash
ros2 node list
ros2 node info /mujoco_simulation_bridge
```


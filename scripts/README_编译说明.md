# MuJoCo节点编译说明

## 一键编译脚本

使用提供的脚本可以一键编译mujoco_node：

```bash
# 普通编译
./scripts/build_mujoco_node.sh

# 清理后重新编译（推荐首次编译或遇到问题时）
./scripts/build_mujoco_node.sh --clean
```

## 脚本功能

编译脚本会自动：

1. **检查ROS2环境** - 验证ROS2 Humble是否安装
2. **检查MuJoCo环境** - 自动检测或使用MUJOCO_ROOT环境变量
3. **编译custom_msgs** - 如果未编译，会自动编译
4. **编译mujoco_node** - 编译MuJoCo节点
5. **验证编译结果** - 检查可执行文件是否生成

## 前置条件

### 1. 设置MUJOCO_ROOT环境变量

在 `~/.bashrc` 中添加：

```bash
export MUJOCO_ROOT=/home/yzc/mujoco
```

然后执行：
```bash
source ~/.bashrc
```

或者临时设置：
```bash
export MUJOCO_ROOT=/home/yzc/mujoco
./scripts/build_mujoco_node.sh
```

### 2. 确保MuJoCo已安装

验证MuJoCo安装：
```bash
ls $MUJOCO_ROOT/include/mujoco/mujoco.h
ls $MUJOCO_ROOT/lib/libmujoco.so
```

## 手动编译步骤

如果脚本无法使用，可以手动编译：

```bash
# 1. Source ROS2环境
source /opt/ros/humble/setup.bash

# 2. 设置MUJOCO_ROOT
export MUJOCO_ROOT=/home/yzc/mujoco

# 3. 编译custom_msgs（如果未编译）
cd src/mj/src/custom_msgs
colcon build
source install/setup.bash

# 4. 编译mujoco_node
cd ../mujoco_node
colcon build
source install/setup.bash
```

## 常见问题

### 1. 找不到MuJoCo

**错误信息：**
```
环境变量 MUJOCO_ROOT 未设置
```

**解决方法：**
```bash
export MUJOCO_ROOT=/home/yzc/mujoco
```

### 2. API不兼容错误

**错误信息：**
```
error: 'const mjData' has no member named 'island_nefc'
error: 'mjDSBL_ISLAND' was not declared
```

**原因：** mujoco_node代码与当前MuJoCo版本不兼容

**解决方法：**
- 使用兼容的MuJoCo版本
- 或修改mujoco_node代码以适配当前MuJoCo版本
- 或使用其他位置已编译的mujoco_node（如果可用）

### 3. 找不到custom_msgs

**错误信息：**
```
Package 'custom_msgs' not found
```

**解决方法：**
```bash
cd src/mj/src/custom_msgs
colcon build
source install/setup.bash
```

### 4. Python模块缺失

**错误信息：**
```
ModuleNotFoundError: No module named 'em'
```

**解决方法：**
```bash
pip install empy
```

## 验证编译结果

编译成功后，检查可执行文件：

```bash
# 检查可执行文件
ls -lh src/mj/src/mujoco_node/install/mujoco_node/lib/mujoco_node/mujoco_node

# 或使用ros2命令
source src/mj/src/mujoco_node/install/setup.bash
ros2 pkg list | grep mujoco_node
```

## 使用编译好的节点

编译完成后，使用启动脚本运行：

```bash
./scripts/start_simulation.sh mujoco
```


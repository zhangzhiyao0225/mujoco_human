#!/bin/bash

# MuJoCo节点一键编译脚本

# 颜色定义
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}MuJoCo节点一键编译脚本${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"
MUJOCO_NODE_DIR="$PROJECT_DIR/src/mj/src/mujoco_node"
CUSTOM_MSGS_DIR="$PROJECT_DIR/src/mj/src/custom_msgs"

# 检查参数
CLEAN_BUILD=false
if [ "$1" == "--clean" ] || [ "$1" == "-c" ]; then
    CLEAN_BUILD=true
    echo -e "${YELLOW}将清理旧的构建文件${NC}"
fi

# 1. 检查ROS2环境
echo -e "${GREEN}[1/5] 检查ROS2环境...${NC}"
if [ ! -f "/opt/ros/humble/setup.bash" ]; then
    echo -e "${RED}错误: ROS2 Humble 未安装或路径不正确${NC}"
    exit 1
fi
source /opt/ros/humble/setup.bash
echo -e "${GREEN}✓ ROS2环境已加载${NC}"

# 2. 检查并设置MUJOCO_ROOT
echo -e "${GREEN}[2/5] 检查MuJoCo环境...${NC}"
if [ -z "$MUJOCO_ROOT" ]; then
    # 尝试自动检测
    if [ -d "/home/yzc/mujoco" ]; then
        export MUJOCO_ROOT="/home/yzc/mujoco"
        echo -e "${GREEN}✓ 自动检测到MUJOCO_ROOT: $MUJOCO_ROOT${NC}"
    else
        echo -e "${RED}错误: MUJOCO_ROOT 环境变量未设置，且无法自动检测${NC}"
        echo "请设置环境变量:"
        echo "  export MUJOCO_ROOT=/path/to/mujoco"
        exit 1
    fi
else
    echo -e "${GREEN}✓ 使用环境变量MUJOCO_ROOT: $MUJOCO_ROOT${NC}"
fi

# 验证MuJoCo路径
if [ ! -f "$MUJOCO_ROOT/include/mujoco/mujoco.h" ]; then
    echo -e "${RED}错误: 在 $MUJOCO_ROOT 中找不到 mujoco.h${NC}"
    exit 1
fi
# 检查库文件（可能在build/lib或lib目录）
MUJOCO_LIB_FOUND=false
if [ -f "$MUJOCO_ROOT/build/lib/libmujoco.so" ] || [ -f "$MUJOCO_ROOT/build/lib/libmujoco.a" ]; then
    MUJOCO_LIB_FOUND=true
    echo -e "${GREEN}✓ 在 $MUJOCO_ROOT/build/lib 中找到MuJoCo库${NC}"
elif [ -f "$MUJOCO_ROOT/lib/libmujoco.so" ] || [ -f "$MUJOCO_ROOT/lib/libmujoco.a" ]; then
    MUJOCO_LIB_FOUND=true
    echo -e "${GREEN}✓ 在 $MUJOCO_ROOT/lib 中找到MuJoCo库${NC}"
fi
if [ "$MUJOCO_LIB_FOUND" = false ]; then
    echo -e "${YELLOW}警告: 在 $MUJOCO_ROOT/lib 或 $MUJOCO_ROOT/build/lib 中找不到 libmujoco.so 或 libmujoco.a${NC}"
    echo -e "${YELLOW}      如果MuJoCo是从源码编译的，库文件可能在build/lib目录${NC}"
fi

# 3. 检查并编译custom_msgs
echo -e "${GREEN}[3/5] 检查custom_msgs...${NC}"
if [ ! -d "$CUSTOM_MSGS_DIR" ]; then
    echo -e "${RED}错误: custom_msgs目录不存在: $CUSTOM_MSGS_DIR${NC}"
    exit 1
fi

cd "$CUSTOM_MSGS_DIR"

# 检查是否已编译
if [ ! -f "install/custom_msgs/lib/libcustom_msgs__rosidl_typesupport_cpp.so" ]; then
    echo -e "${YELLOW}custom_msgs未编译，开始编译...${NC}"
    if ! colcon build 2>&1 | tee /tmp/custom_msgs_build.log; then
        echo -e "${RED}错误: custom_msgs编译失败${NC}"
        echo "查看日志: /tmp/custom_msgs_build.log"
        exit 1
    fi
    echo -e "${GREEN}✓ custom_msgs编译完成${NC}"
else
    echo -e "${GREEN}✓ custom_msgs已编译${NC}"
fi

# Source custom_msgs
if [ -f "install/setup.bash" ]; then
    source install/setup.bash
    echo -e "${GREEN}✓ custom_msgs环境已加载${NC}"
else
    echo -e "${RED}错误: custom_msgs的setup.bash不存在${NC}"
    exit 1
fi

# 4. 编译mujoco_node
echo -e "${GREEN}[4/5] 编译mujoco_node...${NC}"
cd "$MUJOCO_NODE_DIR"

if [ ! -f "CMakeLists.txt" ]; then
    echo -e "${RED}错误: mujoco_node目录不存在或CMakeLists.txt不存在${NC}"
    exit 1
fi

# 清理旧的构建（如果指定）
if [ "$CLEAN_BUILD" = true ]; then
    echo -e "${YELLOW}清理旧的构建文件...${NC}"
    rm -rf build install log
    echo -e "${GREEN}✓ 清理完成${NC}"
fi

# 编译
echo -e "${GREEN}开始编译mujoco_node...${NC}"
echo "工作目录: $(pwd)"
echo "MUJOCO_ROOT: $MUJOCO_ROOT"

if colcon build 2>&1 | tee /tmp/mujoco_node_build.log; then
    echo -e "${GREEN}✓ mujoco_node编译成功！${NC}"
else
    echo -e "${RED}错误: mujoco_node编译失败${NC}"
    echo "查看日志: /tmp/mujoco_node_build.log"
    echo ""
    echo -e "${YELLOW}常见问题:${NC}"
    echo "1. 如果提示找不到MuJoCo，请检查MUJOCO_ROOT环境变量"
    echo "2. 如果提示API不兼容，可能需要更新mujoco_node代码以匹配MuJoCo版本"
    exit 1
fi

# 5. 验证编译结果
echo -e "${GREEN}[5/5] 验证编译结果...${NC}"
EXEC_FOUND=false
POSSIBLE_PATHS=(
    "install/mujoco_node/lib/mujoco_node/mujoco_node"
    "build/mujoco_node/mujoco_node"
)

for path in "${POSSIBLE_PATHS[@]}"; do
    if [ -f "$path" ] && [ -x "$path" ]; then
        echo -e "${GREEN}✓ 找到可执行文件: $path${NC}"
        EXEC_FOUND=true
        break
    fi
done

if [ "$EXEC_FOUND" = false ]; then
    echo -e "${YELLOW}警告: 未找到可执行文件，但编译过程未报错${NC}"
fi

# Source mujoco_node环境
if [ -f "install/setup.bash" ]; then
    source install/setup.bash
    echo -e "${GREEN}✓ mujoco_node环境已加载${NC}"
fi

echo ""
echo -e "${BLUE}========================================${NC}"
echo -e "${GREEN}编译完成！${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""
echo "现在可以使用以下命令启动mujoco_node:"
echo "  ./scripts/start_simulation.sh mujoco"
echo ""
echo "或者直接运行:"
echo "  cd $MUJOCO_NODE_DIR"
echo "  source install/setup.bash"
echo "  ros2 run mujoco_node mujoco_node"


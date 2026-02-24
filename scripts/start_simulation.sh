#!/bin/bash

# MuJoCo仿真系统启动脚本
# 用于启动三个节点：MuJoCo节点、仿真桥接节点、控制节点

# 颜色定义
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}MuJoCo仿真系统启动脚本${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

# 获取脚本所在目录的绝对路径
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_DIR="$( cd "$SCRIPT_DIR/.." && pwd )"


# ====== 动态库搜索路径配置（统一在这里加） ======
# websocket 库
export LD_LIBRARY_PATH="${PROJECT_DIR}/lib/websocket:${LD_LIBRARY_PATH}"
# soem / ethercat 相关库（你已经确定 libsoem 在 lib/dds 里，librobot_ethercat 很可能也在这里）
export LD_LIBRARY_PATH="${PROJECT_DIR}/lib/dds:${LD_LIBRARY_PATH}"
# 自己工程安装的核心库 librobotcore.so
export LD_LIBRARY_PATH="${PROJECT_DIR}/bin/lib:${LD_LIBRARY_PATH}"
# （如果之后发现 librobot_ethercat.so 在其它目录，比如 ${PROJECT_DIR}/lib/ethercat，就再加一行）
# export LD_LIBRARY_PATH="${PROJECT_DIR}/lib/ethercat:${LD_LIBRARY_PATH}"
# ===========================================




# 检查参数
if [ "$1" == "mujoco" ]; then
    echo -e "${GREEN}启动 MuJoCo 仿真节点...${NC}"
    
    # Source ROS2环境（必须先source）
    if [ -f "/opt/ros/humble/setup.bash" ]; then
        source /opt/ros/humble/setup.bash
    else
        echo -e "${YELLOW}错误: ROS2 Humble 未安装或路径不正确${NC}"
        exit 1
    fi
    
    # Source custom_msgs（如果已编译，必须在mujoco_node之前）
    if [ -f "$PROJECT_DIR/src/mj/src/custom_msgs/install/setup.bash" ]; then
        source "$PROJECT_DIR/src/mj/src/custom_msgs/install/setup.bash"
        echo -e "${GREEN}✓ 已加载 custom_msgs 环境${NC}"
    else
        echo -e "${YELLOW}警告: custom_msgs 未找到，请先编译:${NC}"
        echo "  cd src/mj/src/custom_msgs && colcon build"
        exit 1
    fi
    
    # Source mujoco_node（如果已编译）
    if [ -f "$PROJECT_DIR/src/mj/src/mujoco_node/install/setup.bash" ]; then
        source "$PROJECT_DIR/src/mj/src/mujoco_node/install/setup.bash"
        echo -e "${GREEN}✓ 已加载 mujoco_node 环境${NC}"
    else
        echo -e "${YELLOW}错误: mujoco_node 未编译，请先编译:${NC}"
        echo "  cd src/mj/src/mujoco_node && colcon build"
        exit 1
    fi
    
    # 查找可执行文件（尝试多个可能的位置）
    MUJOCO_NODE_EXEC=""
    # 如果设置了环境变量，优先使用
    if [ -n "$MUJOCO_NODE_PATH" ] && [ -f "$MUJOCO_NODE_PATH" ] && [ -x "$MUJOCO_NODE_PATH" ]; then
        MUJOCO_NODE_EXEC="$MUJOCO_NODE_PATH"
        echo -e "${GREEN}使用环境变量指定的可执行文件: $MUJOCO_NODE_PATH${NC}"
    else
        POSSIBLE_PATHS=(
            "$PROJECT_DIR/src/mj/install/mujoco_node/lib/mujoco_node/mujoco_node"
            "$PROJECT_DIR/src/mj/build/mujoco_node/mujoco_node"
            "$PROJECT_DIR/src/mj/src/mujoco_node/install/mujoco_node/lib/mujoco_node/mujoco_node"
            "$PROJECT_DIR/src/mj/src/mujoco_node/build/mujoco_node/mujoco_node"
            "$PROJECT_DIR/src/mj/src/mujoco_node/install/mujoco_node/bin/mujoco_node"
            "/home/yzc/galileo_mini/ros2_ws/install/mujoco_node/lib/mujoco_node/mujoco_node"
            "/home/yzc/galileo_mini/ros2_ws/build/mujoco_node/mujoco_node"
            "/home/yzc/galileo_mini/bjh_deploy/install/mujoco_node/lib/mujoco_node/mujoco_node"
            "/home/yzc/galileo_mini/bjh_deploy/build/mujoco_node/mujoco_node"
            "/home/huahui/zzy/mujoco_node/install/mujoco_node/lib/mujoco_node/mujoco_node"
            "/home/huahui/zzy/mujoco_node/build/mujoco_node/mujoco_node"
        )
        
        for path in "${POSSIBLE_PATHS[@]}"; do
            if [ -f "$path" ] && [ -x "$path" ]; then
                MUJOCO_NODE_EXEC="$path"
                echo -e "${GREEN}找到可执行文件: $path${NC}"
                break
            fi
        done
    fi
    
    # 验证包是否可用，如果不可用则直接运行可执行文件
    if ros2 pkg list 2>/dev/null | grep -q "^mujoco_node$"; then
        echo -e "${GREEN}使用 ros2 run 启动...${NC}"
        cd "$PROJECT_DIR/src/mj/src/mujoco_node"
        ros2 run mujoco_node mujoco_node
    elif [ -n "$MUJOCO_NODE_EXEC" ] && [ -f "$MUJOCO_NODE_EXEC" ]; then
        echo -e "${GREEN}直接运行可执行文件: $MUJOCO_NODE_EXEC${NC}"
        # 切换到mujoco_node目录，确保相对路径正确
        cd "$PROJECT_DIR/src/mj/src/mujoco_node"
        # 设置库路径
        export LD_LIBRARY_PATH="$PROJECT_DIR/src/mj/src/custom_msgs/install/custom_msgs/lib:$LD_LIBRARY_PATH"
        if [ -n "$MUJOCO_ROOT" ]; then
            # 优先使用build/lib（源码编译的MuJoCo）
            if [ -d "$MUJOCO_ROOT/build/lib" ]; then
                export LD_LIBRARY_PATH="$MUJOCO_ROOT/build/lib:$LD_LIBRARY_PATH"
            fi
            # 也添加lib目录（如果存在）
            if [ -d "$MUJOCO_ROOT/lib" ]; then
                export LD_LIBRARY_PATH="$MUJOCO_ROOT/lib:$LD_LIBRARY_PATH"
            fi
        else
            # 尝试自动检测MUJOCO_ROOT
            if [ -d "/home/yzc/mujoco" ]; then
                export MUJOCO_ROOT="/home/yzc/mujoco"
                if [ -d "/home/yzc/mujoco/build/lib" ]; then
                    export LD_LIBRARY_PATH="/home/yzc/mujoco/build/lib:$LD_LIBRARY_PATH"
                fi
                if [ -d "/home/yzc/mujoco/lib" ]; then
                    export LD_LIBRARY_PATH="/home/yzc/mujoco/lib:$LD_LIBRARY_PATH"
                fi
            fi
        fi
        # 运行可执行文件
        "$MUJOCO_NODE_EXEC"
    else
        echo -e "${YELLOW}错误: 找不到 mujoco_node 可执行文件${NC}"
        echo ""
        echo -e "${YELLOW}注意: mujoco_node 代码可能与当前MuJoCo版本不兼容${NC}"
        echo ""
        echo "请尝试以下方法之一:"
        echo ""
        echo "方法1: 如果mujoco_node在其他位置已编译，请设置环境变量:"
        echo "  export MUJOCO_NODE_PATH=/path/to/mujoco_node"
        echo ""
        echo "方法2: 修复mujoco_node代码以兼容当前MuJoCo版本后编译:"
        echo "  cd $PROJECT_DIR/src/mj/src/mujoco_node"
        echo "  export MUJOCO_ROOT=/home/yzc/mujoco  # 或你的MuJoCo路径"
        echo "  source /opt/ros/humble/setup.bash"
        echo "  source ../custom_msgs/install/setup.bash"
        echo "  colcon build"
        echo ""
        echo "方法3: 使用兼容的MuJoCo版本重新编译"
        exit 1
    fi

elif [ "$1" == "bridge" ]; then
    echo -e "${GREEN}启动仿真桥接节点...${NC}"
    cd "$PROJECT_DIR"
    # Source ROS2环境
    source /opt/ros/humble/setup.bash
    # Source custom_msgs（如果已编译）
    if [ -f "src/mj/src/custom_msgs/install/setup.bash" ]; then
        source src/mj/src/custom_msgs/install/setup.bash
    fi
    # 运行桥接节点（优先使用bin目录，否则使用build目录）
    if [ -f "$PROJECT_DIR/bin/mujoco_simulation_bridge" ]; then
        "$PROJECT_DIR/bin/mujoco_simulation_bridge"
    elif [ -f "$PROJECT_DIR/build/mujoco_simulation_bridge" ]; then
        "$PROJECT_DIR/build/mujoco_simulation_bridge"
    else
        echo -e "${YELLOW}错误: 找不到 mujoco_simulation_bridge 可执行文件${NC}"
        echo -e "${YELLOW}请先编译项目: cd $PROJECT_DIR && mkdir -p build && cd build && cmake .. && make${NC}"
        exit 1
    fi

elif [ "$1" == "control" ]; then
    echo -e "${GREEN}启动控制节点...${NC}"
    cd "$PROJECT_DIR"
    # 优先使用bin目录，否则使用build目录
    if [ -f "$PROJECT_DIR/bin/RobotControl_Dog" ]; then
        "$PROJECT_DIR/bin/RobotControl_Dog"
    elif [ -f "$PROJECT_DIR/build/RobotControl_Dog" ]; then
        "$PROJECT_DIR/build/RobotControl_Dog"
    else
        echo -e "${YELLOW}错误: 找不到 RobotControl_Dog 可执行文件${NC}"
        echo -e "${YELLOW}请先编译项目: cd $PROJECT_DIR && mkdir -p build && cd build && cmake .. && make${NC}"
        exit 1
    fi

elif [ "$1" == "all" ]; then
    echo -e "${GREEN}在三个终端中分别启动节点...${NC}"
    echo ""
    echo -e "${YELLOW}终端1 - MuJoCo节点:${NC}"
    echo "  $0 mujoco"
    echo ""
    echo -e "${YELLOW}终端2 - 仿真桥接节点:${NC}"
    echo "  $0 bridge"
    echo ""
    echo -e "${YELLOW}终端3 - 控制节点:${NC}"
    echo "  $0 control"
    echo ""

    else
        echo -e "${YELLOW}使用方法:${NC}"
        echo "  $0 [mujoco|bridge|control|all]"
        echo ""
        echo -e "${BLUE}参数说明:${NC}"
        echo "  mujoco  - 启动 MuJoCo 仿真节点"
        echo "  bridge  - 启动仿真桥接节点"
        echo "  control - 启动控制节点"
        echo "  all     - 显示所有启动命令"
        echo ""
        echo -e "${BLUE}启动顺序:${NC}"
        echo "  1. 首先启动 MuJoCo 节点: $0 mujoco"
        echo "  2. 然后启动桥接节点: $0 bridge"
        echo "  3. 最后启动控制节点: $0 control"
        echo ""
        echo -e "${BLUE}编译mujoco_node:${NC}"
        echo "  如果mujoco_node未编译，请运行:"
        echo "    ./scripts/build_mujoco_node.sh"
        echo "  或清理后重新编译:"
        echo "    ./scripts/build_mujoco_node.sh --clean"
        echo ""
    fi


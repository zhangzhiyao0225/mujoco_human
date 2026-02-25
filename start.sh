#!/bin/bash

PASSWORD="abc123"

# 如果不是 root，自动输入密码提权
if [ "$EUID" -ne 0 ]; then 
    echo "$PASSWORD" | sudo -S bash "$0" "$@"
    exit $?
fi

cd /home/norco/human/build || {
    echo "错误：无法进入目录"
    exit 1
}

# 加载 ROS2
source /opt/ros/humble/setup.bash
export ROS_DOMAIN_ID=30

echo "=== 启动 RobotControl_Dog ==="
echo "时间: $(date)"
echo "ROS_DOMAIN_ID: $ROS_DOMAIN_ID"
echo "=========================="

./RobotControl_Dog

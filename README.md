# RobotDogControl

#### 介绍
Humanoid控制工程

#### 软件架构
软件架构说明


#### 安装教程

sudo add-apt-repository ppa:ubuntu-toolchain-r/test
sudo apt update
sudo apt install gcc-13 g++-13

cmake .. -DCMAKE_CXX_COMPILER=g++-13 -DCMAKE_CXX_STANDARD=20
make -j4

#### 使用说明
example为使用案例
1.  RobotControlCommandProcessor.h  Fast-DDS接受数据
2.  RobotControlModule.cpp 建立发布者，监听者
3.  Fast-DDS domainID 接收端：21 发送端：20


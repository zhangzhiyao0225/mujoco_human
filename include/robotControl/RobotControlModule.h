#ifndef ROBOTCONTROLMODULE_H
#define ROBOTCONTROLMODULE_H
 
#pragma once
/*
 * @Description:yunkong模块
 * @Author: zzy
 * @Date: 2025-11-08 10:25:03
 * @LastEditTime: 2025-11-08 10:25:03
 */
#include <memory>
#include "RobotMessageNode.h"
#include <iostream>
#include <vector>
#include "LogDefine.h"
#include "bitbot_kernel/kernel/kernel_dds_pub_base.h"
#include "bitbot_kernel/kernel/kernel_dds_pub_tpl.hpp"
// PUB
#include "robotdds/RobotData.h"
#include "robotdds/RobotDataPubSubTypes.h"

// SUB
#include "robotdds/RobotRecvData.h"
#include "robotdds/RobotRecvDataPubSubTypes.h"

#include "bitbot_kernel/kernel/kernel_dds_backend.h"
#include "bitbot_kernel/kernel/kernel_dds_sub_tpl.hpp"
#include "RobotControlCommandProcessor.h"
#include "robotControl/RobotControlHander.h"

namespace ovinf
{
    class RobotMyMj;
    class RobotReal;
}

 using RobotT = ovinf::RobotMyMj;
// using RobotT = ovinf::RobotReal;

using namespace std;
using namespace bitbot;
class RobotControlModule : public RobotMessageNode
{

public:
    RobotControlModule(string name = "");

    ~RobotControlModule() = default;
    // 虚函数：发送单播消息
    virtual void sendMessageTo(const RobotMessage &message) override;
    // 虚函数：发送广播消息
    virtual void broadcastMessage(const RobotMessage &message) override;
    // 虚函数：接收消息
    virtual void receiveMessage(const RobotMessage &message) override;

    // 发布者发送消息
    void sendMessagePublisher(RobotControlCommand rc);

private:
    // 注册所有状态节点到状态机
    void registerAllStates();

    std::thread worker_thread_;
    std::shared_ptr<bitbot::BackPublisher> publish_;
    std::shared_ptr<bitbot::BackSubscriber> subscriber_;
    std::shared_ptr<RobotControlHander> robot_hander_;
    std::shared_ptr<RobotT> robot_;
};

#endif // ROBOTCONTROLMODULE_H

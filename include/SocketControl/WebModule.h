#pragma once
/*
 * @Description:网络模块
 * @Author: zzy
 * @Date: 2024-11-08 10:25:03
 * @LastEditTime: 2024-11-08 10:25:03
 */
#include <memory>
#include "RobotMessageNode.h"
#include <iostream>
#include <vector>
#include "WebControlHander.h"
#include "LogDefine.h"
#include "WebsocketClient.h"
#include "HttpHander.h"

using namespace std;

class RobotWebModule : public RobotMessageNode
{

public:
    RobotWebModule(string name = "");

    ~RobotWebModule();
    // 虚函数：发送单播消息
    virtual void sendMessageTo(const RobotMessage &message) override;
    // 虚函数：发送广播消息
    virtual void broadcastMessage(const RobotMessage &message) override;
    // 虚函数：接收消息
    virtual void receiveMessage(const RobotMessage &message) override;

    /// @brief mqtt数据发送
    /// @param topic 主题
    /// @param message 数据
    void mqttSendMessage(string topic, string message);
    
    /// @brief mqtt接收
    /// @param topic 主题
    /// @param value 内容
    void mqttMessage(string topic, string value);

    /// @brief web发送数据
    void websocketSendMessage(string data);

    /// @brief 发送机器人状态给mqtt
    void robotSendStatus();
private:
    std::shared_ptr<RobotHTTP> m_RobotHTTP;
    std::mutex mutex_;
    std::thread worker_thread_;
};

#include "WebModule.h"
#include "RobotMessageManger.h"
#include "config/RobotConfig.hpp"
#include "robotstatustrans.hpp"
#include "LogDefine.h"

RobotWebModule::RobotWebModule(string name)
{
    SetNodeName(name);

    // websocket客户端
    if (RobotconfigInstance->GetWebEnable())
    {
        RobotWebControlHanderInstance->setModule(this);
        RobotWebControlHanderInstance->start();
    }

    worker_thread_ = std::thread(&RobotWebModule::robotSendStatus, this);
}

RobotWebModule::~RobotWebModule()
{
}

void RobotWebModule::sendMessageTo(const RobotMessage &message)
{
    if (manage)
    {
        manage->sendMessage(message); // 通过管理类发送消息到队列
    }
}

void RobotWebModule::broadcastMessage(const RobotMessage &message)
{
    if (manage)
    {
        manage->sendMessage(message); // 通过管理类发送广播消息到队列
    }
}

void RobotWebModule::receiveMessage(const RobotMessage &message)
{
}

void RobotWebModule::mqttSendMessage(string topic, string message)
{

    ThreadPoolInstance->submit([this, topic, message]() {

    });
}

void RobotWebModule::mqttMessage(string topic, string value)
{
    if (topic == "RobotWebData")
    {
        websocketSendMessage(value);
    }
}

void RobotWebModule::websocketSendMessage(string data)
{
    ThreadPoolInstance->submit([this, data]()
                               { RobotWebsocketClientInstance->sendDatatoWeb(data); });
}

void RobotWebModule::robotSendStatus()
{
    while (true)
    {
        std::string json = RobotStatusTransInstance->Serialize();
           
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

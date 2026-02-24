#pragma once

#include <iostream>
#include <ostream>
#include <queue>
#include <string>
#include <vector>
#include <unordered_set>
#include <mutex>
#include <algorithm>
#include "RobotMessageBus.h"
#include "LogDefine.h"

using namespace std;

class RobotMessageManger : public RobotMessageBus
{
private:
    std::queue<RobotMessage> messageQueue;
    std::condition_variable messageCV;
    std::mutex queueMutex;
    bool stopProcessing;
    std::thread workerThread;

    void processMessages();

public:
    RobotMessageManger();
    ~RobotMessageManger() override;

    // 实现基类接口
    void registerNode(const std::shared_ptr<RobotMessageNode> &node) override;
    void dispatchMessage(const RobotMessage &message) override;
    void broadcast(const RobotMessage &message) override;
    void sendMessage(const RobotMessage &message) override;

    bool running;
};

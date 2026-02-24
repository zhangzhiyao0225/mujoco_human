#include "RobotMessageManger.h"
#include <iostream>

RobotMessageManger::RobotMessageManger() : stopProcessing(false)
{
    workerThread = std::thread(&RobotMessageManger::processMessages, this);
    running = true;
}

RobotMessageManger::~RobotMessageManger()
{
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        stopProcessing = true;
    }
    messageCV.notify_all();
    workerThread.join();
    running = false;
}

void RobotMessageManger::registerNode(const std::shared_ptr<RobotMessageNode> &node)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    nodes[node->GetNodeName()] = node;
    node->setManage(this);
}

void RobotMessageManger::dispatchMessage(const RobotMessage &message)
{
    std::lock_guard<std::mutex> lock(queueMutex);

    if (nodes.find(message.Getreciver()) != nodes.end())
    {
        // std::cout << "receiveMessage" << std::endl;
        nodes[message.Getreciver()]->receiveMessage(message);
    }
    else
    {
        // std::cout << "Receiver not found: " << message.Getreciver() << std::endl;
    }
}

void RobotMessageManger::broadcast(const RobotMessage &message)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    for (const auto &pair : nodes)
    {
        if (pair.first != message.Getsender())
        {
            pair.second->receiveMessage(message);
        }
    }
}

void RobotMessageManger::sendMessage(const RobotMessage &message)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    // std::cout << "Adding message to queue: " << message.Getreciver() << std::endl;
    messageQueue.push(message);

    messageCV.notify_one(); // 通知处理线程有新消息
}

void RobotMessageManger::processMessages()
{
    while (true)
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        // std::cout << "Waiting for messages or stop signal" << std::endl;
        messageCV.wait(lock, [this]()
                       { return !messageQueue.empty() || stopProcessing; });

        if (stopProcessing && messageQueue.empty())
        {
            break;
        }

        RobotMessage message = messageQueue.front();
        messageQueue.pop();
        lock.unlock();

        if (message.Getreciver().empty())
        {
            broadcast(message); // 广播消息
        }
        else
        {
            dispatchMessage(message); // 单播消息
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

#ifndef MODULE_INITIALIZER_H
#define MODULE_INITIALIZER_H

#pragma once

#include <iostream>
#include <memory>
#include <thread>
#include <vector>
#include <future>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <shared_mutex>
#include "RobotMessageManger.h"
#include "config/RobotConfig.hpp"
#include <WebModule.h>
#include "rosmodule.h"
#include <RobotControlModule.h>
 
class ModuleInitializer
{
public:
    ModuleInitializer(RobotMessageManger &messageManager);

    // 初始化所有模块
    void initializeAllModules();

    // 等待所有模块初始化完成
    void waitForInitialization();

public:
    // 初始化单个模块
    void initializeModule();
    RobotMessageManger &m_messageManager;
    std::vector<std::future<void>> m_initializationFutures;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_isInitialized;
};

#endif // MODULE_INITIALIZER_H

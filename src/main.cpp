#include <memory>
#include <csignal>
#include "RobotModuleInitializer.h"
#include "thread/ThreadPool.h"
#include "CrashHandler.hpp"

static RobotMessageManger manage;

int main()
{
    //初始化配置
    RobotconfigInstance->serial("../config/config.json");

    // 初始化线程池
    ThreadPoolInstance->setThreadCount(10);

    //init ros
    std::shared_ptr<RosStatusBridge> ros_bridge = std::make_shared<RosStatusBridge>();

    // 创建模块初始化管理器
    ModuleInitializer initializer(manage);

    // 开始初始化所有模块
    initializer.initializeAllModules();

    // 等待所有模块初始化完成
    initializer.waitForInitialization();

    while (true)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return 0;
}

#include "RobotModuleInitializer.h"

ModuleInitializer::ModuleInitializer(RobotMessageManger &messageManager)
    : m_messageManager(messageManager), m_isInitialized(false)
{
}

void ModuleInitializer::initializeAllModules()
{
    // std::shared_ptr<RobotWebModule> m_RobotWebModule = std::make_shared<RobotWebModule>("RobotWebModule");
    // m_messageManager.registerNode(m_RobotWebModule);

    std::shared_ptr<RobotControlModule> m_RobotControlModule = std::make_shared<RobotControlModule>("RobotControlModule");
    m_messageManager.registerNode(m_RobotControlModule);
    
    std::unique_lock<std::mutex> lock(m_mutex);
    m_isInitialized = true;
    m_cv.notify_all();
}

void ModuleInitializer::initializeModule()
{
    // 模拟初始化过程
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Initialized module" << std::endl;
}

void ModuleInitializer::waitForInitialization()
{
    std::unique_lock<std::mutex> lock(m_mutex);
    m_cv.wait(lock, [this]
              { return m_isInitialized; });
    // 等待所有模块初始化完成
    for (auto &future : m_initializationFutures)
    {
        future.get();
    }
}

#include "RobotControlHander.h"
#include "RobotControlModule.h"
// #include "robotstatustrans.hpp"
#include "robotControl/data_center/DataCenter.h"
#include "robotControl/state_machine/RobotStateMachine.h"
#include "robotdds/RobotData.h"
#include "utils/realtime_setting.h"
#include <array>

RobotControlHander::RobotControlHander() = default;

RobotControlHander::~RobotControlHander()
{
    StopThread();
}

void RobotControlHander::setModule(RobotControlModule *module)
{
    m_RobotControlModule = module;
    StartThread();
}

void RobotControlHander::SetMachineData()
{
    // 从数据中心读取关节命令（使用手动加锁解锁）
    auto& motor_commands_data = DataCenterInstance->getMotorCommandsData();
    motor_commands_data.LockRead();
    auto* motor_commands_ptr = motor_commands_data.GetPtr();
    
    // 获取实际关节数量
    size_t joint_num = DataCenterInstance->getJointNum();
    
    // 复制数据
    std::array<MotorCommand, DEFAULT_JOINT_NUM> motor_commands = *motor_commands_ptr;
    
    motor_commands_data.UnlockRead();
    
    // 构造 RobotControlCommand
    RobotControlCommand rc;
    timestamp = duration_cast<microseconds>(system_clock::now().time_since_epoch()).count();
    rc.timestamp(timestamp);
    
    // 设置电机命令
    rc.motors(std::move(motor_commands));
    
    // 设置紧急停止和上电标志
    rc.emergency_stop(false);
    rc.power_on(true);
    
    // 发送到硬件层
    if (m_RobotControlModule)
    {
        m_RobotControlModule->sendMessagePublisher(rc);
    }

}

void RobotControlHander::StartThread()
{
    running_ = true;
    thread_ = std::thread(&RobotControlHander::ThreadFunc, this);
}

void RobotControlHander::StopThread()
{
    running_ = false;
    if (thread_.joinable())
        thread_.join();
}

void RobotControlHander::ThreadFunc()
{
    std::chrono::microseconds p(2000U);
    std::chrono::high_resolution_clock::time_point s, e;
    

    while (running_ && m_RobotControlModule)
    {
        s = std::chrono::high_resolution_clock::now();
        
        // 运行状态机（执行当前状态的Execute和Output方法）
        RobotStateMachineInstance->run();
        
        // 然后从数据中心读取命令并发送
        SetMachineData();
        

        e = std::chrono::high_resolution_clock::now();
        auto c = std::chrono::duration_cast<std::chrono::microseconds>(e - s);
        auto l = p - c;
        if (l > std::chrono::microseconds(0)) [[likely]]
        {
            std::this_thread::sleep_for(l);
        }
        else
        {
            // std::cout << "maybe timeout in current run " << l.count() << std::endl;
        }
        // std::this_thread::sleep_for(std::chrono::microseconds(1500));
    }
}
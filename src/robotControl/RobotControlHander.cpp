#include "RobotControlHander.h"
#include "RobotControlModule.h"
#include "robotstatustrans.hpp"
#include "robotControl/data_center/DataCenter.h"
#include "robotControl/state_machine/RobotStateMachine.h"
#include "robotdds/RobotData.h"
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

void RobotControlHander::GetMachineData()
{
    // 从 RobotStatusTrans 读取所有电机状态并写入数据中心（使用手动加锁解锁）
    // 注意：根据ModelId索引，而不是数组索引，因为硬件接口可能按底层ID顺序填充
    auto& motor_states_data = DataCenterInstance->getMotorStatesData();
    motor_states_data.LockWrite();
    auto* motor_states_ptr = motor_states_data.GetPtr();
    
    size_t motor_count = RobotStatusTransInstance->GetListCountOfRobotMotorState();
    // 限制在MAX_JOINT_NUM以内（因为数组大小固定为MAX_JOINT_NUM）
    size_t actual_count = (motor_count > MAX_JOINT_NUM) ? MAX_JOINT_NUM : motor_count;
    
    // 先初始化为默认值
    for (size_t i = 0; i < MAX_JOINT_NUM; ++i)
    {
        (*motor_states_ptr)[i] = MotorState();
    }
    
    // 根据ModelId索引存储数据（ModelId就是控制层索引）
    size_t valid_count = 0;
    for (size_t i = 0; i < actual_count; ++i)
    {
        MotorState motor_state = RobotStatusTransInstance->GetItemOfRobotMotorState(i);
        uint32_t model_id = motor_state.ModelId();
        
        // ModelId就是控制层索引，直接使用
        if (model_id < MAX_JOINT_NUM)
        {
            (*motor_states_ptr)[model_id] = motor_state;
            valid_count++;
        }
        else
        {
            std::cerr << "[RobotControlHander] 警告：ModelId " << model_id << " 超出范围，跳过" << std::endl;
        }
    }
    
    motor_states_data.UnlockWrite();
    
    // 更新数据中心中的实际关节数量
    DataCenterInstance->updateJointNum(valid_count);
    
    // 从 RobotStatusTrans 读取IMU数据并写入数据中心（使用手动加锁解锁）
    // IMU数据在 RobotStatusTrans 中存储为9个double值：
    // 0: Roll, 1: Pitch, 2: Yaw, 3: A_x, 4: A_y, 5: A_z, 6: W_x, 7: W_y, 8: W_z
    auto& imu_data_data = DataCenterInstance->getIMUDataData();
    imu_data_data.LockWrite();
    auto* imu_data_ptr = imu_data_data.GetPtr();
    
    if (RobotStatusTransInstance->GetListCountOfRobotIMU_Waist() >= 9)
    {
        imu_data_ptr->Roll(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(0));
        imu_data_ptr->Pitch(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(1));
        imu_data_ptr->Yaw(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(2));
        imu_data_ptr->A_x(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(3));
        imu_data_ptr->A_y(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(4));
        imu_data_ptr->A_z(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(5));
        imu_data_ptr->W_x(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(6));
        imu_data_ptr->W_y(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(7));
        imu_data_ptr->W_z(RobotStatusTransInstance->GetItemOfRobotIMU_Waist(8));
    }
    
    imu_data_data.UnlockWrite();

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
    while (running_ && m_RobotControlModule)
    {
        // 先读取数据并写入数据中心
        GetMachineData();
        
        // 运行状态机（执行当前状态的Execute和Output方法）
        RobotStateMachineInstance->run();
        
        // 然后从数据中心读取命令并发送
        SetMachineData();
        
        std::this_thread::sleep_for(std::chrono::microseconds(1500));
    }
}

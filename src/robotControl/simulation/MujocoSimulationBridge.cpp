#include "robotControl/simulation/MujocoSimulationBridge.h"
#include "robotdds/RobotDataPubSubTypes.h"
#include "robotdds/RobotRecvDataPubSubTypes.h"
#include "bitbot_kernel/kernel/kernel_dds_sub_tpl.hpp"
#include "bitbot_kernel/kernel/kernel_dds_pub_tpl.hpp"
#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>
#include <rclcpp/rclcpp.hpp>

// 包含ROS2消息类型
// 注意：需要先编译安装custom_msgs包
// include路径设置为: install/custom_msgs/include/custom_msgs
// 所以头文件路径应该是: custom_msgs/msg/actuator_cmds.hpp
#include "custom_msgs/msg/actuator_cmds.hpp"

// DDS命令处理器 - 使用全局变量来传递bridge实例
namespace
{
MujocoSimulationBridge* g_bridge_instance = nullptr;
}

namespace msgproc
{
class SimulationBridgeCommandProcessor : public ::bitbot::ProcDataAdaptor<SimulationBridgeCommandProcessor, RobotControlCommand>
{
public:
    ResCodeEnumType Proc(RobotControlCommand &&data, void *userData)
    {
        (void)userData; // 不使用userData，使用全局变量
        if (g_bridge_instance)
        {
            g_bridge_instance->onRobotControlCommand(std::move(data));
        }
        return RC_Ok;
    }
};
}

MujocoSimulationBridge::MujocoSimulationBridge()
    : ros_running_(false)
    , initialized_(false)
    , has_joint_state_(false)
    , has_imu_(false)
    , dds_running_(false)
{
}

MujocoSimulationBridge::~MujocoSimulationBridge()
{
    stop();
}

void MujocoSimulationBridge::initialize(
    const std::map<std::string, size_t>& joint_name_mapping,
    const std::map<size_t, std::string>& actuator_name_mapping,
    const std::vector<uint32_t>& model_id_sequence)
{
    std::lock_guard<std::mutex> lock(mutex_);
    
    joint_name_to_motor_idx_ = joint_name_mapping;
    motor_idx_to_actuator_name_ = actuator_name_mapping;
    motor_model_ids_ = model_id_sequence;
    
    if (motor_model_ids_.size() < MOTOR_Count)
    {
        std::cout << "[MujocoSimulationBridge] 警告：提供的ModelId数量(" << motor_model_ids_.size()
                  << ")小于预期(" << MOTOR_Count << ")，使用索引值补齐" << std::endl;
        for (size_t i = motor_model_ids_.size(); i < MOTOR_Count; ++i)
        {
            motor_model_ids_.push_back(static_cast<uint32_t>(i));
        }
    }
    else if (motor_model_ids_.size() > MOTOR_Count)
    {
        std::cout << "[MujocoSimulationBridge] 提供的ModelId数量(" << motor_model_ids_.size()
                  << ")大于预期(" << MOTOR_Count << ")，将只使用前" << MOTOR_Count << "个" << std::endl;
        motor_model_ids_.resize(MOTOR_Count);
    }
    
    initialized_ = true;
    
    std::cout << "[MujocoSimulationBridge] 初始化完成，关节映射数量: " 
              << joint_name_mapping.size() << std::endl;
    
    // 打印执行器映射用于调试
    std::cout << "[MujocoSimulationBridge] 执行器映射:" << std::endl;
    for (const auto& [idx, name] : motor_idx_to_actuator_name_)
    {
        std::cout << "  索引 " << idx << " -> " << name << std::endl;
    }
    
    std::cout << "[MujocoSimulationBridge] ModelId顺序:" << std::endl;
    model_id_to_motor_idx_.clear();
    bottom_to_control_idx_map_.clear();
    
    // 构建ModelId到底层索引的映射
    for (size_t i = 0; i < motor_model_ids_.size(); ++i)
    {
        uint32_t model_id = motor_model_ids_[i];
        model_id_to_motor_idx_[model_id] = i;
        std::cout << "  底层索引 " << i << " -> ModelId " << model_id << std::endl;
    }
    
    // 构建底层索引到控制层索引的映射
    // 底层顺序：FR(0-2), FL(3-5), RR(6-8), RL(9-11)
    // 控制层顺序：FL(0-2), FR(3-5), RL(6-8), RR(9-11)
    // ModelId就是控制层索引，它们是一样的
    // 映射关系：
    //   底层索引 0-2 (FR) -> 控制层索引 3-5 (ModelId 3-5)
    //   底层索引 3-5 (FL) -> 控制层索引 0-2 (ModelId 0-2)
    //   底层索引 6-8 (RR) -> 控制层索引 9-11 (ModelId 9-11)
    //   底层索引 9-11 (RL) -> 控制层索引 6-8 (ModelId 6-8)
    for (size_t bottom_idx = 0; bottom_idx < motor_model_ids_.size(); ++bottom_idx)
    {
        uint32_t model_id = motor_model_ids_[bottom_idx];
        // ModelId就是控制层索引，直接使用
        size_t control_idx = static_cast<size_t>(model_id);
        
        bottom_to_control_idx_map_[bottom_idx] = control_idx;
        std::cout << "  底层索引 " << bottom_idx << " (ModelId=" << model_id 
                  << ") -> 控制层索引 " << control_idx << std::endl;
    }
}

void MujocoSimulationBridge::start()
{
    if (!initialized_)
    {
        std::cerr << "[MujocoSimulationBridge] 错误：未初始化，请先调用initialize()" << std::endl;
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    
    if (ros_running_ || dds_running_)
    {
        std::cout << "[MujocoSimulationBridge] 已经启动" << std::endl;
        return;
    }

    // 初始化ROS2（如果还没有初始化）
    if (!rclcpp::ok())
    {
        int argc = 0;
        char** argv = nullptr;
        rclcpp::init(argc, argv);
    }

    // 创建ROS2节点
    ros_node_ = std::make_shared<rclcpp::Node>("mujoco_simulation_bridge");

    // 创建ROS2订阅者
    auto qos = rclcpp::QoS(rclcpp::KeepLast(1)).best_effort();
    
    joint_state_sub_ = ros_node_->create_subscription<sensor_msgs::msg::JointState>(
        "joint_states", qos,
        std::bind(&MujocoSimulationBridge::jointStateCallback, this, std::placeholders::_1));

    imu_sub_ = ros_node_->create_subscription<sensor_msgs::msg::Imu>(
        "imu_data", qos,
        std::bind(&MujocoSimulationBridge::imuCallback, this, std::placeholders::_1));

    // 创建ROS2发布者
    actuator_cmd_pub_ = ros_node_->create_publisher<custom_msgs::msg::ActuatorCmds>(
        "actuators_cmds", qos);

    // 初始化DDS发布者（发布RobotData）
    bitbot::BackPublisherInitParam pa;
    pa.participantName = "Participant_SimulationBridge";
    pa.topicName = "RobotDataTopic";
    pa.typeName = "RobotData";
    
    ::eprosima::fastdds::dds::DataWriterQos wqos = ::eprosima::fastdds::dds::DATAWRITER_QOS_DEFAULT;
    wqos.reliability().kind = ::eprosima::fastdds::dds::ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
    wqos.history().kind = ::eprosima::fastdds::dds::HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
    wqos.history().depth = 1;
    pa.pubQos.wq = &wqos;

    SIMPLE_INIT_PUB_PTR(robot_data_publisher_, RobotData, 21, &pa);
    robot_data_publisher_->Startup();

    // 初始化DDS订阅者（订阅RobotControlCommand）
    bitbot::BackSubscriberInitParam sa;
    sa.participantName = "Participant_SimulationBridge";
    sa.topicName = "RobotControlCommandTopic";
    sa.typeName = "RobotControlCommand";
    
    ::eprosima::fastdds::dds::DataReaderQos rqos = ::eprosima::fastdds::dds::DATAREADER_QOS_DEFAULT;
    rqos.reliability().kind = ::eprosima::fastdds::dds::ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
    rqos.history().kind = ::eprosima::fastdds::dds::HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
    rqos.history().depth = 1;
    sa.subQos.rq = &rqos;

    // 创建自定义处理器
    auto worker_ptr = std::make_shared<::bitbot::ReadWorkerTpl<RobotControlCommand, ::msgproc::SimulationBridgeCommandProcessor>>(1024);
    auto listener = std::make_shared<::bitbot::BackSubListener>(worker_ptr);
    robot_control_command_subscriber_ = std::make_shared<::bitbot::BackSubscriber>(20, new RobotControlCommandPubSubType, worker_ptr, listener);
    robot_control_command_subscriber_->InitParam(&sa);
    robot_control_command_subscriber_->Startup();

    // 设置全局bridge实例指针，用于回调
    g_bridge_instance = this;

    // 启动ROS2 spin线程
    ros_running_ = true;
    ros_spin_thread_ = std::thread(&MujocoSimulationBridge::rosSpinThread, this);

    // 启动DDS订阅处理线程
    dds_running_ = true;
    dds_subscriber_thread_ = std::thread(&MujocoSimulationBridge::ddsSubscriberThread, this);

    std::cout << "[MujocoSimulationBridge] 已启动ROS2和DDS接口" << std::endl;
}

void MujocoSimulationBridge::stop()
{
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (!ros_running_ && !dds_running_)
    {
        return;
    }

    ros_running_ = false;
    dds_running_ = false;

    // 清除全局指针
    if (g_bridge_instance == this)
    {
        g_bridge_instance = nullptr;
    }

    if (ros_node_)
    {
        rclcpp::shutdown();
    }

    if (ros_spin_thread_.joinable())
    {
        ros_spin_thread_.join();
    }

    if (dds_subscriber_thread_.joinable())
    {
        dds_subscriber_thread_.join();
    }

    if (robot_data_publisher_)
    {
        robot_data_publisher_.reset();
    }

    if (robot_control_command_subscriber_)
    {
        robot_control_command_subscriber_.reset();
    }

    std::cout << "[MujocoSimulationBridge] 已停止" << std::endl;
}

void MujocoSimulationBridge::run()
{
    start();
    
    // 主循环：定期发布RobotData
    auto rate = std::chrono::microseconds(2000); // 500Hz = 2000微秒
    while (ros_running_ && dds_running_ && rclcpp::ok())
    {
        publishRobotData();
        std::this_thread::sleep_for(rate);
    }
}

void MujocoSimulationBridge::jointStateCallback(const sensor_msgs::msg::JointState::SharedPtr msg)
{
    static bool printed = false;
    if (!printed)
    {
//        std::cout << "\n===== MuJoCo joint_states order =====" << std::endl;
//        for (size_t i = 0; i < msg->name.size(); ++i)
//        {
//            std::cout << "[" << i << "] "
//                      << msg->name[i]
//                      << "  pos=" << msg->position[i]
//                      << std::endl;
//        }
//        std::cout << "====================================\n" << std::endl;
        printed = true;
    }

    std::lock_guard<std::mutex> lock(data_mutex_);
    latest_joint_state_ = *msg;
    has_joint_state_ = true;

}

void MujocoSimulationBridge::imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    latest_imu_ = *msg;
    has_imu_ = true;
}

void MujocoSimulationBridge::onRobotControlCommand(RobotControlCommand&& cmd)
{
    publishActuatorCommands(cmd);
}

void MujocoSimulationBridge::publishRobotData()
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    
    if (!has_joint_state_ || !has_imu_)
    {
        return; // 数据不完整，不发布
    }

    if (!robot_data_publisher_)
    {
        return;
    }

    RobotData robot_data;

    // 设置时间戳
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    robot_data.timestamp(timestamp);

    // 转换关节状态
    std::array<MotorState, 24> motor_states;
    for (auto& state : motor_states)
    {
        state = MotorState(); // 初始化为默认值
    }

    for (size_t i = 0; i < latest_joint_state_.name.size(); ++i)
    {
        const std::string& joint_name = latest_joint_state_.name[i];
        
        auto it = joint_name_to_motor_idx_.find(joint_name);
        if (it == joint_name_to_motor_idx_.end())
        {
            continue;
        }

        size_t motor_idx = it->second;
        if (motor_idx >= MOTOR_Count)
        {
            continue;
        }

        float position = (i < latest_joint_state_.position.size()) ? static_cast<float>(latest_joint_state_.position[i]) : 0.0f;
        float velocity = (i < latest_joint_state_.velocity.size()) ? static_cast<float>(latest_joint_state_.velocity[i]) : 0.0f;
        float effort = (i < latest_joint_state_.effort.size()) ? static_cast<float>(latest_joint_state_.effort[i]) : 0.0f;

        // 找到底层索引对应的控制层索引
        auto control_it = bottom_to_control_idx_map_.find(motor_idx);
        if (control_it == bottom_to_control_idx_map_.end())
        {
            std::cerr << "[MujocoSimulationBridge] 警告：未找到底层索引 " << motor_idx 
                      << " 到控制层索引的映射，跳过该关节" << std::endl;
            continue;
        }
        
        size_t control_idx = control_it->second;
        if (control_idx >= MOTOR_Count)
        {
            std::cerr << "[MujocoSimulationBridge] 警告：控制层索引 " << control_idx 
                      << " 超出范围，跳过该关节" << std::endl;
            continue;
        }

        // 按照控制层索引存储数据（控制层期望的顺序）
        motor_states[control_idx].CurrentPosition(position);
        motor_states[control_idx].CurrentVelocity(velocity);
        motor_states[control_idx].CurrentCurrent(effort);
        motor_states[control_idx].TargetPosition(position);
        motor_states[control_idx].TargetVelocity(0.0f);
        motor_states[control_idx].TargetCurrent(0.0f);
        motor_states[control_idx].MotorTemperature(25.0f);
        motor_states[control_idx].DriverTemperature(25.0f);
        motor_states[control_idx].JointMode(0);
        motor_states[control_idx].CanId(motor_idx);  // 底层CAN编号
        motor_states[control_idx].EtherCatId(motor_idx);
        motor_states[control_idx].ModelId(getModelIdForIndex(motor_idx));  // 控制层ModelId
    }

    robot_data.motors(std::move(motor_states));

    // 转换IMU数据
    IMUData imu_data;
    imu_data.ImuId(0);

    // 从四元数提取欧拉角
    tf2::Quaternion q(
        latest_imu_.orientation.x,
        latest_imu_.orientation.y,
        latest_imu_.orientation.z,
        latest_imu_.orientation.w);

    tf2::Matrix3x3 m(q);
    double roll, pitch, yaw;
    m.getRPY(roll, pitch, yaw);

    imu_data.Roll(static_cast<float>(roll));
    imu_data.Pitch(static_cast<float>(pitch));
    imu_data.Yaw(static_cast<float>(yaw));
    imu_data.A_x(static_cast<float>(latest_imu_.linear_acceleration.x));
    imu_data.A_y(static_cast<float>(latest_imu_.linear_acceleration.y));
    imu_data.A_z(static_cast<float>(latest_imu_.linear_acceleration.z));
    imu_data.W_x(static_cast<float>(latest_imu_.angular_velocity.x));
    imu_data.W_y(static_cast<float>(latest_imu_.angular_velocity.y));
    imu_data.W_z(static_cast<float>(latest_imu_.angular_velocity.z));
    imu_data.ImuTemp(25.0f);

    IMUData imu_data_2;
    imu_data_2.Roll(static_cast<float>(roll));
    imu_data_2.Pitch(static_cast<float>(pitch));
    imu_data_2.Yaw(static_cast<float>(yaw));
    imu_data_2.A_x(static_cast<float>(latest_imu_.linear_acceleration.x));
    imu_data_2.A_y(static_cast<float>(latest_imu_.linear_acceleration.y));
    imu_data_2.A_z(static_cast<float>(latest_imu_.linear_acceleration.z));
    imu_data_2.W_x(static_cast<float>(latest_imu_.angular_velocity.x));
    imu_data_2.W_y(static_cast<float>(latest_imu_.angular_velocity.y));
    imu_data_2.W_z(static_cast<float>(latest_imu_.angular_velocity.z));
    imu_data_2.ImuTemp(25.0f);

    std::array<IMUData, 2> imu_datas;
    imu_datas[0] = std::move(imu_data);
    imu_datas[1] = std::move(imu_data_2);
    robot_data.imu(std::move(imu_datas));

    // 设置其他字段
    robot_data.battery_voltage(12.0f); // 仿真中设为固定值
    robot_data.emergency_stop(false);

    // 发布（使用BackPublisher的PushData模板方法）
    robot_data_publisher_->PushData(std::move(robot_data));
}

uint32_t MujocoSimulationBridge::getModelIdForIndex(size_t motor_idx) const
{
    if (motor_idx < motor_model_ids_.size())
    {
        return motor_model_ids_[motor_idx];
    }
    return static_cast<uint32_t>(motor_idx);
}

void MujocoSimulationBridge::publishActuatorCommands(const RobotControlCommand& cmd)
{
    if (!ros_node_ || !actuator_cmd_pub_)
    {
        return;
    }

    custom_msgs::msg::ActuatorCmds actuator_cmds_msg;

    // 遍历所有电机命令，根据ModelId查找对应的执行器
    const auto& motors = cmd.motors();
    // size_t joint_num = std::min(static_cast<size_t>(14), motors.size());
    size_t joint_num = motors.size();
    for (size_t i = 0; i < joint_num; ++i)
    {
        const MotorCommand& motor_cmd = motors[i];

        if (!motor_cmd.enable())
        {
            continue;
        }

        // 根据ModelId查找对应的底层索引
        uint32_t model_id = motor_cmd.ModelId();
        auto model_it = model_id_to_motor_idx_.find(model_id);
        if (model_it == model_id_to_motor_idx_.end())
        {
            // 如果找不到ModelId映射，尝试使用数组索引作为后备方案
            std::cerr << "[MujocoSimulationBridge] 警告：未找到ModelId " << model_id 
                      << " 的映射，跳过该命令" << std::endl;
            continue;
        }

        size_t motor_idx = model_it->second;

        // 根据底层索引查找执行器名称
        auto actuator_it = motor_idx_to_actuator_name_.find(motor_idx);
        if (actuator_it == motor_idx_to_actuator_name_.end())
        {
            std::cerr << "[MujocoSimulationBridge] 警告：未找到电机索引 " << motor_idx 
                      << " 的执行器名称，跳过该命令" << std::endl;
            continue;
        }

        const std::string& actuator_name = actuator_it->second;

        std::cout << "[PUBLISH CMD] "
          << "i=" << i
          << " ModelId=" << model_id
          << " motor_idx=" << motor_idx
          << " actuator=" << actuator_name
          << " target_pos=" << motor_cmd.TargetPosition()
          << std::endl;


        actuator_cmds_msg.actuators_name.push_back(actuator_name);
        actuator_cmds_msg.pos.push_back(motor_cmd.TargetPosition());
        actuator_cmds_msg.vel.push_back(motor_cmd.TargetVelocity());
        actuator_cmds_msg.kp.push_back(motor_cmd.Kp());
        actuator_cmds_msg.kd.push_back(motor_cmd.Kd());
        actuator_cmds_msg.torque.push_back(motor_cmd.TargetTorque());
        
        float torque_limit = (motor_cmd.CurrentLimit() > 0.0f) ? motor_cmd.CurrentLimit() : 200.0f;
        actuator_cmds_msg.torque_limit.push_back(torque_limit);
    }

    if (!actuator_cmds_msg.actuators_name.empty())
    {
//        std::cout << "actuator_cmds_msg.actuators_name: " << actuator_cmds_msg.actuators_name.size() << std::endl;
        actuator_cmd_pub_->publish(actuator_cmds_msg);
    }
}

void MujocoSimulationBridge::rosSpinThread()
{
    rclcpp::spin(ros_node_);
}

void MujocoSimulationBridge::ddsSubscriberThread()
{
    // DDS订阅处理在主线程中通过ReadWorker自动处理
    // 这里可以添加额外的处理逻辑
    while (dds_running_)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}


#include "RobotControlModule.h"
#include "RobotMessageManger.h"
#include "config/RobotConfig.hpp"
#include "robotstatustrans.hpp"
#include "LogDefine.h"
#include "state_machine/RobotStateMachine.h"
#include "nodes/joint_default.h"
#include "nodes/joint_down.h"
#include "nodes/joint_passive.h"
#include "ovinf/controller/init_pos.hpp"

 #include "ovinf/robot/hhfc_my/robot_my_mj.hpp"
#include "ovinf/robot/hhfc_real/robot_real.hpp"
#include "nodes/policy_ctl_leg_only.hpp"
#include "nodes/policy_ctr_leg_waist.hpp"
#include "nodes/policy_ctr_21dof.hpp"

RobotControlModule::RobotControlModule(string name)
{
    SetNodeName(name);

    // 初始化DDS发布者和订阅者
    BackSubscriberInitParam sa;
    sa.participantName = "Participant_Publisher";
    sa.topicName = "RobotDataTopic";
    sa.typeName = "RobotData";
    ::eprosima::fastdds::dds::DataReaderQos rQos = ::eprosima::fastdds::dds::DATAREADER_QOS_DEFAULT;
    rQos.reliability().kind = ::eprosima::fastdds::dds::ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
    rQos.history().kind = ::eprosima::fastdds::dds::HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
    rQos.history().depth = 1;
    sa.subQos.rq = &rQos;

    SIMPLE_INIT_SUB_PTR(subscriber_, RobotData, 21, &sa);
    subscriber_->Startup();

    BackPublisherInitParam pa;
    pa.participantName = "Participant_Subscriber";
    pa.topicName = "RobotControlCommandTopic";
    pa.typeName = "RobotControlCommand";

    ::eprosima::fastdds::dds::DataWriterQos qos = ::eprosima::fastdds::dds::DATAWRITER_QOS_DEFAULT;
    qos.reliability().kind = ::eprosima::fastdds::dds::ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
    qos.history().kind = ::eprosima::fastdds::dds::HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
    qos.history().depth = 1;
    pa.pubQos.wq = &qos;
 
    SIMPLE_INIT_PUB_PTR(publish_, RobotControlCommand, 20, &pa);

    publish_->Startup();

    //

    // robot
    YAML::Node config = YAML::LoadFile("../config/robot_model/robot.yaml");
    robot_ = std::make_shared<RobotT>(config["RobotConfig"], DataCenterInstance);

    // // 注册所有状态节点到状态机
    registerAllStates();

    // 初始化状态机（设置配置目录并进入默认DEFAULT状态）
    std::string config_dir = "../config/robot_control/";
    std::cout << "[RobotControlModule] 开始初始化状态机..." << std::endl;
    RobotStateMachineInstance->initialize(config_dir);
    // 初始化motor数据
    config_dir = "../config/simulation/joint_mapping.yaml";
    RobotStateMachineInstance->loadMotorDirectionFromYamlFile(config_dir);

    robot_hander_ = std::make_shared<RobotControlHander>();
    robot_hander_->setModule(this);
}

void RobotControlModule::sendMessageTo(const RobotMessage &message)
{
    if (manage)
    {
        manage->sendMessage(message); // 通过管理类发送消息到队列
    }
}

void RobotControlModule::broadcastMessage(const RobotMessage &message)
{
    if (manage)
    {
        manage->sendMessage(message); // 通过管理类发送广播消息到队列
    }
}

void RobotControlModule::receiveMessage(const RobotMessage &message)
{
    // 提取用户命令ID，将其转换为状态ID
    RobotMessageID command_id = message.GetID();
    ControlStateMachineID target_state = RobotStateMachineInstance->mapCommandToState(command_id);

    // 如果指令不触发状态切换，直接返回
    if (target_state == ControlStateMachineID::INVALID)
    {
        return;
    }

    // 检查当前状态是否支持切换到目标状态
    if (RobotStateMachineInstance->canSwitchTo(target_state))
    {
        // 支持切换，直接修改数据中心的 state_machine_id_
        // 状态机会在下一周期的 run() 中检测到变化并执行切换
        DataCenterInstance->updateStateMachineID(target_state);
        std::cout << "[RobotControlModule] 请求切换到状态: "
                  << static_cast<int>(target_state)
                  << " (" << RobotStateMachineInstance->getStateName(target_state) << ")" << std::endl;
    }
    else
    {
        // 不支持切换，打印错误信息
        std::cerr << "[RobotControlModule] 状态转换不支持: 当前状态 "
                  << RobotStateMachineInstance->getCurrentStateName()
                  << " 无法切换到 "
                  << RobotStateMachineInstance->getStateName(target_state) << std::endl;
    }
}

void RobotControlModule::sendMessagePublisher(RobotControlCommand rc)
{
    if (publish_)
    {
//         std::array<MotorCommand, 24> motors = rc.motors();
//         for (size_t i = 0; i < 24; i++)
//         {
//             int kp = motors[i].Kp();
//             int kd = motors[i].Kd();
//             double pos = motors[i].TargetPosition();
//             int model_id = motors[i].ModelId();
//             std::cout << "kp: " << kp << " kd: " << kd << " pos: " << pos << " model_id: " << model_id << std::endl;
//         }

        publish_->PushData(std::move(rc));
    }
}

void RobotControlModule::registerAllStates()
{
    // 创建所有状态节点
    auto passive_state = std::make_shared<JointPassive>();
    auto stand_state = std::make_shared<ovinf::PolicyCtrLegWaist>(robot_);
    auto walk_state = std::make_shared<ovinf::PolicyCtr21DoF>(robot_);
    auto init_state = std::make_shared<ovinf::InitPosController>(robot_);
    // 注册到状态机
    RobotStateMachineInstance->registerState(ControlStateMachineID::DEFAULT, init_state);
    RobotStateMachineInstance->registerState(ControlStateMachineID::PASSIVE, passive_state);
    RobotStateMachineInstance->registerState(ControlStateMachineID::RL_Stant_CONTROL, stand_state);
    RobotStateMachineInstance->registerState(ControlStateMachineID::RL_Walk_CONTROL, walk_state);

    std::cout << "[RobotControlModule] 已注册所有状态节点" << std::endl;
}

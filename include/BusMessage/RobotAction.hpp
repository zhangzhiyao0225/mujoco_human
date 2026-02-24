#pragma once
#include <string>
#include <vector>
#include "WebsocketClient.h"
#include "nlohmann/json.hpp"
using json = nlohmann::json;

class RobotAction
{
public:
    /// @brief 紧急停止
    static void RobotEmergencyShutdown()
    {
        std::string msg = R"({"type":"events","data":"{\"events\":[{\"name\":\"stop\",\"value\":1}]}"} )";
        RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief Power on 9
    static void RobotPowerOn()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_record\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_record\",\"value\":2}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"power_on\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"power_on\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 启动状态机 8
    static void RobotStartStateMachine()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"start\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"start\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 初始化位 p
    static void RobotInitPose()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"init_pose\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"init_pose\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 启动AI推理 r
    static void RobotStartInference()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"run_policy\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"run_policy\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 站立策略 1
    static void RobotEnableStandingPolicy()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_standing_policy\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_standing_policy\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 行走策略 2
    static void RobotEnableWalkingPolicy()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_warking_policy\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_warking_policy\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /// @brief 强健策略 3
    static void RobotEnableRobustPolicy()
    {
        std::vector<std::string> msgs = {
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_robust_policy\",\"value\":1}]}"} )",
            R"({"type":"events","data":"{\"events\":[{\"name\":\"enable_robust_policy\",\"value\":2}]}"} )"};
        for (const auto &msg : msgs)
            RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }

    /*
    //行动过程中让机器人停止，xyw都设为0
    "set_vel_x"：对应 RY（右摇杆Y轴，上下推，前后速度)
    "set_vel_y"：对应 -RX（右摇杆X轴，左右推，左右速度，带负号）
    "set_vel_w"：对应 -LX（左摇杆X轴，左右推，自转速度，带负号）
    */
    static void RobotSendVelocity(const std::string &name, double value)
    {
        int64_t vel_value = *reinterpret_cast<int64_t *>(&value);
        // std::string msg = "{\"data\":\"{\\\"events\\\":[{\\\"name\\\":\\\"" + name +
        //                   "\\\",\\\"value\\\":" + std::to_string(value) +
        //                   "}]}," + "\"type\":\"events\"}";
        // std::string msg = R"({"type":"events","data":{\"events\":[{\"name\":")" + name + R"(\",\"value\":)" + std::to_string(value) + R"(}]}})";
        std::string msg = R"({"data":"{\"events\":[{\"name\":\")" + name +
                    R"(\",\"value\":)" + std::to_string(vel_value) +
                    R"(}]}", "type":"events"})";

        RobotWebsocketClientInstance->sendDatatoWeb(msg);
    }
};

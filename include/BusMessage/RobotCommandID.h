#pragma once

// Emergency shutdown
// 右扳机（RT）按到底（大于0.9）时，发送 stop 指令，执行紧急停止。
// Start connection
// 十字键上（DPadY > 0.9）且未连接时，置 is_connected=true，启动 WebSocket 连接。
// Stop connection
// 十字键下（DPadY < -0.9）且已连接时，置 is_connected=false，清零速度偏置，断开 WebSocket。
// Power on
// Y键（黄键）且已连接时，先发送“enable_record”指令，再发“power_on”指令，通常是机器人主电上电/启动。
// Start state machine
// B键（红键）且已连接时，发送“start”指令，通常是开始主状态机（如步态等）。
// Init pose
// A键（绿键）且已连接时，发送“init_pose”指令，通常是机器人回到初始/安全/待命位。
// Start inference
// 右摇杆按下（RS）且已连接时，发送“run_policy”指令，可能是启用AI推理/智能动作。
// Enable standing policy
// X键（蓝键）且已连接时，发送“enable_standing_policy”，比如站立动作模式。
// Enable walking policy
// LB键（左肩键）且已连接时，发送“enable_warking_policy”，如切换到行走策略。
// Enable robust policy
// RB键（右肩键）且已连接时，发送“enable_robust_policy”，可能是增强/容错模式。

enum RobotMessageID
{
    MessageTest = 0,
    Robot_Camera_Dengrous = 1,
    //喊话
    Robot_Sound,
    //robot action
    Robot_PowerOn,
    Robot_Shutdown,
    Robot_StartMachine,
    Robot_InitPose,
    Robot_StartInference,
    RObot_Stand,
    Robot_Walk,
    Robot_Robust
};


struct RobotStatusData
{
    float x = 0, y = 0, yaw = 0;
    int battery = 0, commStatus = 0, robotStatus = 0, warning = 0;
    double ArmL[6] = {0};  // 左臂
    double ArmR[6] = {0};  // 右臂
    double LegL[6] = {0};  // 左腿
    double LegR[6] = {0};  // 右腿
};
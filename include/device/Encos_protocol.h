#ifndef ENCOS_PROTOCOL_H
#define ENCOS_PROTOCOL_H

#include "ec_comm/can_dev_bus_msg.h"

#define ENCOS_MOTOR_ID_BUILD_TO_U16(o, h, l) (((o) = (((h) & 0xFF) << 8) | ((l) & 0xFF)), (o))
#define ENCOS_MOTOR_ID_BUILD_FROM_U16(o, h, l) (h) = (((o) >> 8) & 0xFF), (l) = (((o) & 0xFF) & 0xFF)

// QUERY PARAMS
// NONE
#define QUERY_MOTOR_CTRL_PARAM_NIL 0
#define QUERY_MOTOR_CTRL_PARAM_POSITION 1
#define QUERY_MOTOR_CTRL_PARAM_VELOCITY 2
#define QUERY_MOTOR_CTRL_PARAM_CURRENT 3
#define QUERY_MOTOR_CTRL_PARAM_POWER 4
#define QUERY_MOTOR_CTRL_PARAM_ACCELERATION 5
#define QUERY_MOTOR_CTRL_PARAM_MAGNETIC_FLUX_LINKAGE_OBSERVATION 6
#define QUERY_MOTOR_CTRL_PARAM_DISTURBANCE_COMPENSATION 7
#define QUERY_MOTOR_CTRL_PARAM_KP 8
#define QUERY_MOTOR_CTRL_PARAM_KD 9
#define QUERY_MOTOR_CTRL_PARAM_TORQUE 22
#define QUERY_MOTOR_CTRL_PARAM_FP_KP_RANGE 23
#define QUERY_MOTOR_CTRL_PARAM_FP_KD_RANGE 24
#define QUERY_MOTOR_CTRL_PARAM_FP_POSITION_RANGE 25
#define QUERY_MOTOR_CTRL_PARAM_FP_VELOCITY_RANGE 26
#define QUERY_MOTOR_CTRL_PARAM_FP_TORQUE_RANGE 27
#define QUERY_MOTOR_CTRL_PARAM_FP_CURRENT_RANGE 28
#define QUERY_MOTOR_CTRL_PARAM_MCU_UUID 29
#define QUERY_MOTOR_CTRL_PARAM_HW_SW_VERSION 30
#define QUERY_MOTOR_CTRL_PARAM_CAN_TIMEOUT_PROTECTED 31
#define QUERY_MOTOR_CTRL_PARAM_CUR_KP_KI 32
#define QUERY_MOTOR_CTRL_PARAM_VELO_KP_KI 33
#define QUERY_MOTOR_CTRL_PARAM_POS_KP_KD 34
// #define QUERY_MOTOR_CTRL_PARAM_POS_KP_KI 35
// #define QUERY_MOTOR_CTRL_PARAM_FP_POS_KP_KD 36
#define QUERY_MOTOR_CTRL_PARAM_BRAKER_LOCK_STATUS 37

// CONVERT
#define ENCOS_CONVERT_TO_MOTOR(uidata, uimin, uimax, uizero, hwmin, hwmax, hwzero) \
    (((uidata) - (uizero)) * (((hwmax) - (hwmin)) / ((uimax) - (uimin))) + (hwzero))

#define ENCOS_CONVERT_FROM_MOTOR(hwdata, uimin, uimax, uizero, hwmin, hwmax, hwzero) \
    (((hwdata) - (hwzero)) * (((uimax) - (uimin)) / ((hwmax) - (hwmin))) + (uizero))

#define ENCOS_KP_CONVERT_TO_MOTOR(kp) ENCOS_CONVERT_TO_MOTOR(kp, 0.0, 500.0, 0.0, 0.0, 4095.0, 0.0)
#define ENCOS_KD_CONVERT_TO_MOTOR(kd) ENCOS_CONVERT_TO_MOTOR(kd, 0.0, 5.0, 0.0, 0.0, 512.0, 0.0)
#define ENCOS_POS_CONVERT_TO_MOTOR(pos) ENCOS_CONVERT_TO_MOTOR(pos, -12.5, 12.5, 0.0, 0.0, 65535.0, 32768.0)
#define ENCOS_VELO_CONVERT_TO_MOTOR(v) ENCOS_CONVERT_TO_MOTOR(v, -18, 18, 0.0, 0.0, 4095, 2048.0)
#define ENCOS_TORQUE_CONVERT_TO_MOTOR(t) ENCOS_CONVERT_TO_MOTOR(t, -30, 30, 0.0, 0.0, 4095, 2048.0)

#define ENCOS_KP_CONVERT_FROM_MOTOR(kp) ENCOS_CONVERT_FROM_MOTOR(kp, 0.0, 500.0, 0.0, 0.0, 4095.0, 0.0)
#define ENCOS_KD_CONVERT_FROM_MOTOR(kd) ENCOS_CONVERT_FROM_MOTOR(kd, 0.0, 50.0, 0.0, 0.0, 512.0, 0.0)
#define ENCOS_POS_CONVERT_FROM_MOTOR(pos) ENCOS_CONVERT_FROM_MOTOR(pos, -12.5, 12.5, 0.0, 0.0, 65535.0, 32768.0)
#define ENCOS_VELO_CONVERT_FROM_MOTOR(v) ENCOS_CONVERT_FROM_MOTOR(v, -18, 18, 0.0, 0.0, 4095, 2048.0)
#define ENCOS_TORQUE_CONVERT_FROM_MOTOR(t) ENCOS_CONVERT_FROM_MOTOR(t, -30, 30, 0.0, 0.0, 4095, 2048.0)

namespace bitbot
{

    class EncosProtocol
    {
    public:
        // Query patterns

        static void UpdateSetCanId(CAN_Device_Msg &data, const uint16_t oldid, const uint16_t newid);
        static void UpdateQueryParam(CAN_Device_Msg &data, const uint16_t motor_id, const uint8_t key);
    };
    extern CAN_Device_Command_Pattern g_ActionSetZeroPattern;
    extern CAN_Device_Command_Pattern g_ActionSetMotorIdPattern;
    extern CAN_Device_Command_Pattern g_ActionResetMotorIdPattern;
    extern CAN_Device_Command_Pattern g_QueryMotorCommModePattern;
    extern CAN_Device_Command_Pattern g_QueryMotorIdPattern;
    extern CAN_Device_Command_Pattern g_QueryParamPattern;
}

#endif // ENCOS_PROTOCOL_H

#pragma once

#include "LogControlManger.h"

#define GET_LOGGER(moduleName) LOG_MANAGER.getLogger(moduleName)

#define WEBLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::trace, __VA_ARGS__)
#define WEBLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::debug, __VA_ARGS__)
#define WEBLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::info, __VA_ARGS__)
#define WEBLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::warn, __VA_ARGS__)
#define WEBLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::err, __VA_ARGS__)
#define WEBLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("WebModule"), spdlog::level::critical, __VA_ARGS__)

#define LEGLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::trace, __VA_ARGS__)
#define LEGLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::debug, __VA_ARGS__)
#define LEGLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::info, __VA_ARGS__)
#define LEGLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::warn, __VA_ARGS__)
#define LEGLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::err, __VA_ARGS__)
#define LEGLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("LegModule"), spdlog::level::critical, __VA_ARGS__)

#define NumLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::trace, __VA_ARGS__)
#define NumLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::debug, __VA_ARGS__)
#define NumLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::info, __VA_ARGS__)
#define NumLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::warn, __VA_ARGS__)
#define NumLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::err, __VA_ARGS__)
#define NumLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("NumModule"), spdlog::level::critical, __VA_ARGS__)

#define PLCLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::trace, __VA_ARGS__)
#define PLCLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::debug, __VA_ARGS__)
#define PLCLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::info, __VA_ARGS__)
#define PLCLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::warn, __VA_ARGS__)
#define PLCLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::err, __VA_ARGS__)
#define PLCLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("PLCModule"), spdlog::level::critical, __VA_ARGS__)

#define TaskLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::trace, __VA_ARGS__)
#define TaskLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::debug, __VA_ARGS__)
#define TaskLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::info, __VA_ARGS__)
#define TaskLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::warn, __VA_ARGS__)
#define TaskLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::err, __VA_ARGS__)
#define TaskLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("TaskModule"), spdlog::level::critical, __VA_ARGS__)

#define MQTTLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::trace, __VA_ARGS__)
#define MQTTLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::debug, __VA_ARGS__)
#define MQTTLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::info, __VA_ARGS__)
#define MQTTLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::warn, __VA_ARGS__)
#define MQTTLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::err, __VA_ARGS__)
#define MQTTLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MqttModule"), spdlog::level::critical, __VA_ARGS__)

#define MechineLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::trace, __VA_ARGS__)
#define MechineLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::debug, __VA_ARGS__)
#define MechineLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::info, __VA_ARGS__)
#define MechineLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::warn, __VA_ARGS__)
#define MechineLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::err, __VA_ARGS__)
#define MechineLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("MechineModule"), spdlog::level::critical, __VA_ARGS__)

#define RosLOG_TRACE(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::trace, __VA_ARGS__)
#define RosLOG_DEBUG(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::debug, __VA_ARGS__)
#define RosLOG_INFO(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::info, __VA_ARGS__)
#define RosLOG_WARN(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::warn, __VA_ARGS__)
#define RosLOG_ERROR(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::err, __VA_ARGS__)
#define RosLOG_CRITICAL(...) SPDLOG_LOGGER_CALL(GET_LOGGER("RosModule"), spdlog::level::critical, __VA_ARGS__)

#define LOG_Delete(num) LogManager::getInstance().deleteOldLogs(num)

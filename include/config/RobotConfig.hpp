#include "Sigleton.h"
#include "PublicDefine.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using json = nlohmann::json;
using namespace std;

class Robotconfig
{
private:
    /* data */
public:
    Robotconfig(/* args */);
    ~Robotconfig();

    _PROPERTY(string, RobotName, "robot_humen_power")
    _PROPERTY(string, RobotIP, "192.168.1.124")
    _PROPERTY(int, RobotPort, 4567)
    _PROPERTY(string, RobotNet, "")

    _PROPERTY(int, RobotRunStatus, -1)

    _PROPERTY(bool, WebEnable, false)
    _PROPERTY(string, WebSocketIP, "127.0.0.1")
    _PROPERTY(int, WebSocketPort, 12888)
    _PROPERTY(string, WebSocketUrl, "/console")

    _PROPERTY(bool, MqttEnable, false)
    _PROPERTY(string, MqttIP, "")
    _PROPERTY(int, MqttQos, 1)
    _PROPERTY_MAP(string, string, MqttSendTopics, "")
    _PROPERTY_MAP(string, string, MqttRecvTopics, "")

    _PROPERTY(bool, HttpEnable, false)
    _PROPERTY(string, HttpIP, "");
    _PROPERTY(int, HttpPort, 8080);

public:
    void serial(string config_path);
};

#define RobotconfigInstance Sigleton<Robotconfig>::Instance()

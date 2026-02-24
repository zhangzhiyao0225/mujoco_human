#include "RobotConfig.hpp"
#include <filesystem>
#include <vector>

Robotconfig::Robotconfig(/* args */)
{
}

Robotconfig::~Robotconfig()
{
}

void Robotconfig::serial(string config_path)
{
    std::ifstream configFile(config_path);
    if (!configFile.is_open())
    {
        std::cerr << "无法打开配置文件！路径: " << config_path << std::endl;
        std::cerr << "当前工作目录: " << std::filesystem::current_path().string() << std::endl;
        
        // 尝试其他可能的路径
        std::vector<std::string> alternative_paths = {
            "../config/config.json",
            "../../config/config.json",
            "./config/config.json",
            "config/config.json"
        };
        
        std::cerr << "尝试查找配置文件..." << std::endl;
        bool found = false;
        for (const auto& alt_path : alternative_paths) {
            std::ifstream altFile(alt_path);
            if (altFile.is_open()) {
                std::cerr << "找到配置文件，使用路径: " << alt_path << std::endl;
                config_path = alt_path;
                configFile.close();
                configFile.open(alt_path);
                found = true;
                break;
            } else {
                std::cerr << "  尝试: " << alt_path << " - 不存在" << std::endl;
            }
        }
        
        if (!found || !configFile.is_open()) {
            std::cerr << "错误：尝试了所有可能的路径，仍然无法找到配置文件！" << std::endl;
            return;
        }
    }

    json config;
    configFile >> config;

    // Robot 信息
    std::string robotName = config["Robot"]["Name"];
    SetRobotName(robotName);

    std::string robotIP = config["Robot"]["IP"];
    SetRobotIP(robotIP);

    int robotPort = config["Robot"]["Port"];
    SetRobotPort(robotPort);
    
    std::string net = config["Robot"]["Net"];
    SetRobotNet(net);
    
    bool WebEnable = config["SocketModule"]["WebSocket"]["Enable"];
    SetWebEnable(WebEnable);

    string webIP = config["SocketModule"]["WebSocket"]["IP"];
    SetWebSocketIP(webIP);
    
    int webPort = config["SocketModule"]["WebSocket"]["Port"];
    SetWebSocketPort(webPort);

    string webUrl = config["SocketModule"]["WebSocket"]["Url"];
    SetWebSocketUrl(webUrl);

    bool MqttEnable = config["SocketModule"]["Mqtt"]["Enable"];
    SetMqttEnable(MqttEnable);

    string mqtt_ip = config["SocketModule"]["Mqtt"]["IP"];
    SetMqttIP(mqtt_ip);
    
    int mqtt_qos = config["SocketModule"]["Mqtt"]["Qos"];
    SetMqttQos(mqtt_qos);

    for (auto &[key, value] : config["SocketModule"]["Mqtt"]["SendTopics"].items())
    {
        AddOrSetMqttSendTopics(key, value);
    }

    for (auto &[key, value] : config["SocketModule"]["Mqtt"]["RecvTopics"].items())
    {
        AddOrSetMqttRecvTopics(key, value);
    }

    bool HTTPEnable = config["SocketModule"]["HTTP"]["Enable"];
    SetHttpEnable(HTTPEnable);

    string httpIP = config["SocketModule"]["HTTP"]["IP"];
    SetHttpIP(httpIP);
    
    int httpPort = config["SocketModule"]["HTTP"]["Port"];
    SetHttpPort(httpPort);
    
}
#include "WebsocketClient.h"
#include "WebModule.h"
#include "config/RobotConfig.hpp"
#include <iostream>
// #include <rosControl/robotstatustrans.hpp>

struct lws *m_Client_wsi = nullptr;
static int echo_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len)
{
    switch (reason)
    {
    case LWS_CALLBACK_CLIENT_ESTABLISHED:
        WEBLOG_INFO("web client connect success");
        RobotWebsocketClientInstance->m_running = true;
        break;
    case LWS_CALLBACK_CLOSED:
        m_Client_wsi = nullptr;
        WEBLOG_INFO("web client connect fail");
        RobotWebsocketClientInstance->m_running = false;
        break;
    case LWS_CALLBACK_CLIENT_CONNECTION_ERROR:
        m_Client_wsi = nullptr;
        WEBLOG_INFO("web client connect fail");
        RobotWebsocketClientInstance->m_running = false;
        break;
    case LWS_CALLBACK_CLIENT_RECEIVE:
        RobotWebsocketClientInstance->onReceiveData(wsi, in, len);
        WEBLOG_INFO("web client recive success");
        break;
    case LWS_CALLBACK_CLIENT_WRITEABLE:
        string legJson = R"({"type":"request_data","data":""})";
        if (!legJson.empty() && m_Client_wsi)
        {
            unsigned char cDatatoWeb[2048] = {};
            memcpy(cDatatoWeb, legJson.c_str(), legJson.size());
            cDatatoWeb[legJson.size()] = '\0';
            lws_write(m_Client_wsi, cDatatoWeb, legJson.size(), LWS_WRITE_TEXT);
            WEBLOG_INFO("send web:");
        }
        break;
    }
    return 0;
}

RobotWebsocketClient::RobotWebsocketClient()
{
    int port = RobotconfigInstance->GetWebSocketPort();        // 端口号
    std::string host = RobotconfigInstance->GetWebSocketIP();  // 主机IP
    std::string path = RobotconfigInstance->GetWebSocketUrl(); // path

    // 建议初始化全部置为0
    memset(&m_webInfo, 0, sizeof(m_webInfo));
    memset(&m_webCi, 0, sizeof(m_webCi));

    struct lws_protocols lwsprotocol[2];
    // ws处理协议初始化时，建议将所有内存空间置0
    memset(&lwsprotocol[0], 0, sizeof(lws_protocols));
    memset(&lwsprotocol[1], 0, sizeof(lws_protocols));
    lwsprotocol[0].name = "echo-protocol";
    lwsprotocol[0].callback = echo_callback; // 设置回调函数
    lwsprotocol[0].user = NULL;
    lwsprotocol[0].tx_packet_size = 5120;
    lwsprotocol[0].rx_buffer_size = 5120;
    lwsprotocol[1].name = NULL;
    lwsprotocol[1].callback = NULL;

    m_webInfo.protocols = lwsprotocol;       // 设置处理协议
    m_webInfo.port = CONTEXT_PORT_NO_LISTEN; // 作为ws客户端，无需绑定端口
    // ws和wss的初始化配置不同
    m_webInfo.options = 0; // 如果是wss，需要做全局SSL初始化

    m_webContext = lws_create_context(&m_webInfo); // 创建连接上下文
    if (m_webContext == NULL)
    {
        printf("create context error\n");
    }

    // 初始化连接信息
    m_webCi.context = m_webContext;   // 设置上下文
    m_webCi.address = host.c_str();   // 设置目标主机IP
    m_webCi.port = port;              // 设置目标主机服务端口
    m_webCi.path = path.c_str();      // 设置目标主机服务PATH
    m_webCi.host = m_webCi.address;   // 设置目标主机IP
    m_webCi.origin = m_webCi.address; // 设置目标主机IP
    m_webCi.pwsi = &m_Client_wsi;     // 设置wsi句柄
    m_webCi.userdata = NULL;          // userdata 指针会传递给callback的user参数，一般用作自定义变量传入
    m_webCi.protocol = lwsprotocol[0].name;

    // 尝试连接
    m_Client_wsi = lws_client_connect_via_info(&m_webCi);
    if (m_Client_wsi)
    {
        std::cout << "websocket connect success" << std::endl;
    }
    else
    {
        std::cerr << "Failed to connect to the websocket server." << std::endl;
    }
}

RobotWebsocketClient::~RobotWebsocketClient()
{
    lws_context_destroy(m_webContext);
    stop();
}

void RobotWebsocketClient::setModule(RobotWebModule *pRobotWebModule)
{
    m_pRobotWebModule = pRobotWebModule;

    if (m_pRobotWebModule)
    {
        WEBLOG_INFO("web start!");
    }
}

void RobotWebsocketClient::start()
{
    if (m_pRobotWebModule)
    {
        std::cout << "RobotWebsocketClient start!:" << std::endl;
        m_thread = std::thread(&RobotWebsocketClient::run, this);
    }
    else
    {
        std::cerr << "RobotWebModule is not open or invalid." << std::endl;
    }
}

void RobotWebsocketClient::stop()
{
    std::lock_guard<std::mutex> lock(m_runningMutex);
    if (m_thread.joinable())
    {
        m_thread.join();
    }
}

// void RobotWebsocketClient::run()
// {
//     while (true)
//     {
//         std::lock_guard<std::mutex> lock(m_runningMutex);
//         if (m_webContext)
//         {
//             lws_service(m_webContext, 100); // 每100毫秒检查一次网络活动
//         }
//         if(m_Client_wsi && m_running)
//         {
//             // 发送用户定义的消息，触发回调函数
//             lws_callback_on_writable(m_Client_wsi);
//         }
//         std::this_thread::sleep_for(std::chrono::milliseconds(50));
//     }
// }

void RobotWebsocketClient::run()
{
    while (true)
    {
        {
            std::lock_guard<std::mutex> lock(m_runningMutex);

            if (m_webContext)
            {
                lws_service(m_webContext, 100);
            }

            // 如果没有运行，就尝试重连
            if (!m_running)
            {
                if (!m_Client_wsi)
                {
                    int port = RobotconfigInstance->GetWebSocketPort();        // 端口号
                    std::string host = RobotconfigInstance->GetWebSocketIP();  // 主机IP
                    std::string path = RobotconfigInstance->GetWebSocketUrl(); // path
                    m_webCi.context = m_webContext;
                    m_webCi.address = host.c_str();
                    m_webCi.path    = path.c_str();
                    m_webCi.host    = m_webCi.address;
                    m_webCi.origin  = m_webCi.address;

                    m_Client_wsi = lws_client_connect_via_info(&m_webCi);
                    if (m_Client_wsi)
                        WEBLOG_INFO("Try reconnecting...");
                }
                std::cout<< "reconnect" << std::endl;
            }

            if (m_Client_wsi && m_running)
            {
                lws_callback_on_writable(m_Client_wsi);
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}


void RobotWebsocketClient::onReceiveData(struct lws *wsi, void *data, size_t len)
{
    // // 发送数据
    // RobotMessage message;
    // // 处理接收到的数据
    // string jsonStr = string(static_cast<char *>(data), len);
    // // std::cout << "Received data: " << jsonStr << std::endl;
    // // 输出log
    // WEBLOG_INFO("recive web:" + jsonStr);

    // json j = json::parse(jsonStr);
    // if (j.contains("type") && j.contains("data"))
    // {
    //     std::string type = j["type"];
    //     std::string data_str = j["data"];
    //     if(data_str == "")
    //     {
    //         return;
    //     }
    //     json data_j = json::parse(data_str);

    //     if (data_j.contains("data"))
    //     {
    //         auto arr = data_j["data"];
    //         if (arr.size() >= 126)
    //         {
    //             // 通用安全读取宏
    //             #define GETD(idx) (arr[idx].is_null() ? 0.0 : arr[idx].get<double>())

    //             // 状态与周期
    //             RobotStatusTransInstance->SetSystem_State(GETD(0));
    //             RobotStatusTransInstance->SetPeriods_Count(GETD(1));
    //             RobotStatusTransInstance->SetPeriod_Ms(GETD(2));
    //             RobotStatusTransInstance->SetProcess_Ms(GETD(3));
    //             RobotStatusTransInstance->Setkernel_ms(GETD(4));

    //             // 右肩关节
    //             RobotStatusTransInstance->UpdateItemOfRobotRightArmState(0, GETD(5));
    //             RobotStatusTransInstance->UpdateItemOfRobotRightArm(0, GETD(7));
    //             RobotStatusTransInstance->UpdateItemOfRobotRightArmExpect(0, GETD(8));

    //             // 左肩关节
    //             RobotStatusTransInstance->UpdateItemOfRobotLeftArmState(0, GETD(13));
    //             RobotStatusTransInstance->UpdateItemOfRobotLeftArm(0, GETD(15));
    //             RobotStatusTransInstance->UpdateItemOfRobotLeftArmExpect(0, GETD(16));

    //             // IMU数据（21~29：共9项）
    //             for (int i = 0; i < 9; ++i)
    //                 RobotStatusTransInstance->UpdateItemOfRobotIMU(i, GETD(21 + i));

    //             // 右腿（Pitch, Roll, Yaw, Knee, Ankle0, Ankle1）循环处理
    //             for (int j = 0, base = 30; j < 6; ++j, base += 8) {
    //                 RobotStatusTransInstance->UpdateItemOfRobotRightLegState(j, GETD(base + 0));
    //                 RobotStatusTransInstance->UpdateItemOfRobotRightLeg(j, GETD(base + 2));
    //                 RobotStatusTransInstance->UpdateItemOfRobotRightLegExpect(j, GETD(base + 3));
    //             }

    //             // 左腿
    //             for (int j = 0, base = 78; j < 6; ++j, base += 8) {
    //                 RobotStatusTransInstance->UpdateItemOfRobotLeftLegState(j, GETD(base + 0));
    //                 RobotStatusTransInstance->UpdateItemOfRobotLeftLeg(j, GETD(base + 2));
    //                 RobotStatusTransInstance->UpdateItemOfRobotLeftLegExpect(j, GETD(base + 3));
    //             }

    //             #undef GETD
    //         }
    //     }
    // }
}

void RobotWebsocketClient::sendDatatoWeb(string data)
{
    if (m_Client_wsi && m_running)
    {
        // std::cout << "mqttMessage: " << data << std::endl;
        unsigned char cDatatoWeb[2048] = {};
        memcpy(cDatatoWeb, data.c_str(), data.size());
        cDatatoWeb[data.size()] = '\0';
        lws_write(m_Client_wsi, cDatatoWeb, data.size(), LWS_WRITE_TEXT);
        WEBLOG_INFO("send web:" + data);
    }
}

void RobotWebsocketClient::tryReconnect()
{

    int port = RobotconfigInstance->GetWebSocketPort();        // 端口号
    std::string host = RobotconfigInstance->GetWebSocketIP();  // 主机IP
    std::string path = RobotconfigInstance->GetWebSocketUrl(); // path

    // 建议初始化全部置为0
    memset(&m_webInfo, 0, sizeof(m_webInfo));
    memset(&m_webCi, 0, sizeof(m_webCi));

    struct lws_protocols lwsprotocol[2];
    // ws处理协议初始化时，建议将所有内存空间置0
    memset(&lwsprotocol[0], 0, sizeof(lws_protocols));
    memset(&lwsprotocol[1], 0, sizeof(lws_protocols));
    lwsprotocol[0].name = "echo-protocol";
    lwsprotocol[0].callback = echo_callback; // 设置回调函数
    lwsprotocol[0].user = NULL;
    lwsprotocol[0].tx_packet_size = 5120;
    lwsprotocol[0].rx_buffer_size = 5120;
    lwsprotocol[1].name = NULL;
    lwsprotocol[1].callback = NULL;

    m_webInfo.protocols = lwsprotocol;       // 设置处理协议
    m_webInfo.port = CONTEXT_PORT_NO_LISTEN; // 作为ws客户端，无需绑定端口
    // ws和wss的初始化配置不同
    m_webInfo.options = 0; // 如果是wss，需要做全局SSL初始化

    m_webContext = lws_create_context(&m_webInfo); // 创建连接上下文
    if (m_webContext == NULL)
    {
        printf("create context error\n");
    }

    // 初始化连接信息
    m_webCi.context = m_webContext;   // 设置上下文
    m_webCi.address = host.c_str();   // 设置目标主机IP
    m_webCi.port = port;              // 设置目标主机服务端口
    m_webCi.path = path.c_str();      // 设置目标主机服务PATH
    m_webCi.host = m_webCi.address;   // 设置目标主机IP
    m_webCi.origin = m_webCi.address; // 设置目标主机IP
    m_webCi.pwsi = &m_Client_wsi;     // 设置wsi句柄
    m_webCi.userdata = NULL;          // userdata 指针会传递给callback的user参数，一般用作自定义变量传入
    m_webCi.protocol = lwsprotocol[0].name;

    // 尝试连接
    m_Client_wsi = lws_client_connect_via_info(&m_webCi);
    if (m_Client_wsi)
    {
        std::cout << "websocket connect success" << std::endl;
    }
    else
    {
        std::cerr << "Failed to connect to the websocket server." << std::endl;
    }
}

#include "WebControlHander.h"
#include "WebModule.h"
#include "config/RobotConfig.hpp"

struct lws *m_Webglobal_wsi = nullptr;
static int echo_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len) 
{
    switch(reason)
    {
        case LWS_CALLBACK_ESTABLISHED:
            m_Webglobal_wsi = wsi;
            break;
        case LWS_CALLBACK_CLOSED:
            m_Webglobal_wsi = nullptr;
            break;
        case LWS_CALLBACK_RECEIVE:
            RobotWebControlHanderInstance->onReceiveData(wsi,in,len);
            break;
        case LWS_CALLBACK_USER:
            printf("--------LWS_CALLBACK_USER-------");
            break;
        case LWS_CALLBACK_SERVER_WRITEABLE:
            // string legJson = RobotLegControlGlobalStateInstance->GetJsonstr();
            // if(!legJson.empty() && m_Webglobal_wsi)
            // {
            //     unsigned char cDatatoWeb[2048] = {};
            //     memcpy(cDatatoWeb, legJson.c_str(), legJson.size());
            //     cDatatoWeb[legJson.size()] = '\0';
            //     lws_write(m_Webglobal_wsi, cDatatoWeb, legJson.size(), LWS_WRITE_TEXT);
            //     WEBLOG_INFO("send web:" + legJson);
            // }
            break;
    }
    return 0;
}

RobotWebControlHander::RobotWebControlHander()
{

    int port = RobotconfigInstance->GetWebSocketPort();//端口号
    int opts = 0;//本软件的额外功能选项
    struct lws_protocols protocols[] = { "echo-protocol", echo_callback, 0, 0 ,0, this, 0, 0 };

    //设置m_Webinfo，填充m_Webinfo信息体
    memset(&m_Webinfo,0,sizeof(m_Webinfo));
    m_Webinfo.port = port;
    m_Webinfo.iface=NULL;
    m_Webinfo.protocols = protocols;
    m_Webinfo.extensions = NULL;
    m_Webinfo.ssl_cert_filepath = NULL;  
    m_Webinfo.ssl_private_key_filepath = NULL; 
    m_Webinfo.ssl_ca_filepath = NULL;
    m_Webinfo.gid = -1;  
    m_Webinfo.uid = -1;  
    m_Webinfo.options = opts;  
    m_Webinfo.ka_time = 0;
    m_Webinfo.ka_probes = 0;
    m_Webinfo.ka_interval = 0;

    m_pWebContext = lws_create_context(&m_Webinfo);//创建上下文对面，管理ws
    if (m_pWebContext == NULL) 
    {  
        printf(" Websocket m_pWebContext create error.\n");   
    }
    printf("RobotWebControlHander start");
}

RobotWebControlHander::~RobotWebControlHander()
{
    lws_context_destroy(m_pWebContext);
    stop();
}

void RobotWebControlHander::setModule(RobotWebModule* pRobotWebModule)
{
    m_pRobotWebModule = pRobotWebModule;

    if(m_pRobotWebModule)
    {
        WEBLOG_INFO("web start!");
    }
}

void RobotWebControlHander::start() 
{
     if (m_pRobotWebModule) 
     {
         std::cout << "RobotWebControlHander start!:" << std::endl;
         running = true;
         thread = std::thread(&RobotWebControlHander::run, this);
     } else {
         std::cerr << "RobotWebModule is not open or invalid." << std::endl;
     }
}

void RobotWebControlHander::stop() 
{
    std::lock_guard<std::mutex> lock(runningMutex);
    running = false;
     if (thread.joinable()) 
     {
         thread.join();
     }
}

void RobotWebControlHander::run() 
{
    while (running.load())
    {
        std::lock_guard<std::mutex> lock(runningMutex);
        if(m_pWebContext && m_Webglobal_wsi)
        {
            // 发送用户定义的消息，触发回调函数
            lws_callback_on_writable(m_Webglobal_wsi);
        }
        lws_service(m_pWebContext, 100); // 每100毫秒检查一次网络活动
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void RobotWebControlHander::onReceiveData(struct lws *wsi, void *data, size_t len)
{
    //发送数据
    RobotMessage message;
    // 处理接收到的数据
    std::cout << "Received data: " << std::string(static_cast<char*>(data), len) << std::endl;
    string jsonStr = string(static_cast<char*>(data), len);
//     //输出log
//     WEBLOG_INFO("recive web:" + jsonStr);
//     json parsedJson = json::parse(jsonStr);
//     std::cout << "parsedJson" << std::endl;
//     int m_RotID = /*parsedJson["RotID"]*/1;
//     // std::cout << m_RotID << std::endl;
//     string m_cmdID = parsedJson["ID"];
//     std::cout << m_cmdID << std::endl;

//    // 调用RobotWebModule的方法来处理数据
//     if (m_pRobotWebModule) 
//     {
//         std::cout << "m_pRobotWebModule" << std::endl;
//         message.Setsender(m_pRobotWebModule->GetNodeName());
//         message.Setreciver("LegModule");
//         message.SetJsonData(jsonStr);
//         std::cout << "sendMessageTo" << std::endl;
//         m_pRobotWebModule->sendMessageTo(message);
//         std::cout << "sendMessageTo end" << std::endl;
//     }
//     std::cout << "onReceiveData end" << std::endl;
}

void RobotWebControlHander::sendDatatoWeb(string data)
{
    if(!data.empty())
    {
        unsigned char cDatatoWeb[2048] = {};
        memcpy(cDatatoWeb, data.c_str(), data.size());
        cDatatoWeb[data.size()] = '\0';
        lws_write(m_Webglobal_wsi, cDatatoWeb, data.size(), LWS_WRITE_TEXT);
        WEBLOG_INFO("send web:");
    }
}

#pragma once
/*
 * @Description:web客户端
 * @Author: zzy
 * @Date: 2024-11-08 10:25:03
 * @LastEditTime: 2024-11-08 10:25:03
 */
#include <iostream>
#include <thread>
#include <chrono>
#include "PublicDefine.h"
#include "LogDefine.h"
#include <libwebsockets.h>
#include "RobotCommandID.h"
#include "Sigleton.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;
using namespace std::chrono;

class RobotWebModule;

class RobotWebsocketClient
{
public:
    RobotWebsocketClient();
    ~RobotWebsocketClient();

    /// @brief 客户端设置网络模块
    void setModule(RobotWebModule *pRobotWebModule);
    void tryReconnect();
    // 心跳检测线程
    void start();
    void stop();

    /// @brief 客户端接受函数
    void onReceiveData(struct lws *wsi, void *data, size_t len);

    /// @brief 发送数据
    /// @param data 数据内容
    void sendDatatoWeb(string data);

private:
    void run();

public:
    RobotWebModule *m_pRobotWebModule = nullptr;
    std::thread m_thread;
    std::mutex m_runningMutex;
    std::atomic<bool> m_running;
    struct lws_context_creation_info m_webInfo; // websocket 配置参数
    struct lws_context *m_webContext;           // websocket 连接上下文
    struct lws_client_connect_info m_webCi;     // websocket 连接信息
};
#define RobotWebsocketClientInstance Sigleton<RobotWebsocketClient>::Instance()

/// @brief 回调函数
static int echo_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);

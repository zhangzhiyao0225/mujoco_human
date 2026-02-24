/*
 * @Description:Web服务端
 * @Author: zzy
 * @Date: 2024-11-08 10:25:03
 * @LastEditTime: 2024-11-08 10:25:03
 */
#pragma once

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

class RobotWebControlHander
{
public:
    RobotWebControlHander();
    ~RobotWebControlHander();

    /// @brief 设置网络模块
    /// @param pRobotWebModule 模块指针
    void setModule(RobotWebModule *pRobotWebModule);
    /// @brief 心跳检测
    void start();
    /// @brief 检测停止
    void stop();
    /// @brief web服务端接受数据
    /// @param wsi 
    /// @param data 
    /// @param len 
    void onReceiveData(struct lws *wsi, void *data, size_t len);
    /// @brief 发送数据
    /// @param data 
    void sendDatatoWeb(string data);

private:
    void run();

public:
    RobotWebModule *m_pRobotWebModule = nullptr;
    std::thread thread;
    std::mutex runningMutex;
    std::atomic<bool> running;
    struct lws_context_creation_info m_Webinfo; // 上下文对象的信息
    struct lws_context *m_pWebContext;          // 上下文对象指针
};
#define RobotWebControlHanderInstance Sigleton<RobotWebControlHander>::Instance()

/// @brief websocket回调函数
static int echo_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);

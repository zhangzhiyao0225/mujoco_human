#pragma once
#include <string>
#include <map>
#include "httplib.h"
#include "ThreadPool.h"
#include "LogDefine.h"

class RobotHTTP
{
public:
    RobotHTTP(const std::string &ip, int port)
        : client_(ip.c_str(), port)
    {
        client_.set_read_timeout(5, 0); // 默认5秒超时
//        initRobotDefine();
    }

    // --- 通用HTTP请求 ---
    std::string DoGet(const std::string &path, const std::map<std::string, std::string> &headers = {})
    {
        httplib::Headers h;
        for (const auto &kv : headers)
            h.insert(kv);

        if (auto res = client_.Get(path.c_str(), h))
        {
            if (res->status == 200)
                return res->body;
        }
        return {};
    }

    std::string DoPost(const std::string &path, const std::string &body,
                       const std::string &content_type = "application/json",
                       const std::map<std::string, std::string> &headers = {})
    {
        httplib::Headers h;
        for (const auto &kv : headers)
            h.insert(kv);

        if (auto res = client_.Post(path.c_str(), h, body, content_type.c_str()))
        {
            if (res->status == 200)
                return res->body;
        }
        return {};
    }

    std::string DoPut(const std::string &path, const std::string &body,
                      const std::string &content_type = "application/json",
                      const std::map<std::string, std::string> &headers = {})
    {
        httplib::Headers h;
        for (const auto &kv : headers)
            h.insert(kv);

        if (auto res = client_.Put(path.c_str(), h, body, content_type.c_str()))
        {
            if (res->status == 200)
                return res->body;
        }
        return {};
    }

    // --- 机器人接口 ---
    std::string GetMonitorHeaders()
    {
        return DoGet("/monitor/headers");
    }

    std::string GetStateList()
    {
        return DoGet("/monitor/statelist");
    }

    void SetDefaultHeader(const std::string &key, const std::string &value)
    {
        default_headers_[key] = value;
    }

    // 初始化机器人数据定义
    void initRobotDefine()
    {
        ThreadPoolInstance->submit([this]()
                                   { std::string header = GetMonitorHeaders(); PLCLOG_TRACE(header);});
        ThreadPoolInstance->submit([this]()
                                   { std::string statelist = GetStateList(); PLCLOG_TRACE(statelist);});
    }

private:
    httplib::Client client_;
    std::map<std::string, std::string> default_headers_;
};

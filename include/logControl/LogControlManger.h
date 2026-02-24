#pragma once
/*
 * @Description:log管理类
 * @Author: zzy
 * @Date: 2024-11-08 10:25:03
 * @LastEditTime: 2024-11-08 10:25:03
 */
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/fmt/bin_to_hex.h>
#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <string>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <algorithm>
#include <limits.h>

using namespace std;
// 定义 FolderInfo 结构体
struct FolderInfo
{
    std::string path;
    time_t creationTime;
};
class LogManager
{
public:
    static LogManager &getInstance()
    {
        static LogManager instance;
        return instance;
    }

    // 获取或创建日志记录器
    std::shared_ptr<spdlog::logger> getLogger(const std::string &moduleName);
    /// @brief 删除日志
    /// @param days 天数
    void deleteOldLogs(int days);
    /// @brief 删除文件夹
    /// @param dirPath 路径
    void removeDirectory(const char *dirPath);

private:
    LogManager()
    {
    }
    LogManager(const LogManager &) = delete;
    LogManager &operator=(const LogManager &) = delete;

    std::unordered_map<std::string, std::shared_ptr<spdlog::logger>> m_Loggers;
    std::mutex m_mutex;
    size_t m_maxFileSize; // 日志文件的最大大小
};
#define LOG_MANAGER LogManager::getInstance()

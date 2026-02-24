#include "LogControlManger.h"

std::shared_ptr<spdlog::logger> LogManager::getLogger(const std::string &moduleName)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_Loggers.find(moduleName);
    if (it == m_Loggers.end())
    {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);

        std::stringstream ss;
        ss << std::put_time(std::localtime(&in_time_t), "%Y_%m_%d_%H_%M_%S");
        std::string sLocaTime = ss.str();

        std::stringstream ssDate;
        ssDate << std::put_time(std::localtime(&in_time_t), "%Y_%m_%d");
        std::string currentDate = ssDate.str();

        std::string rootLogpath = "../log/";
        std::string folderPath = rootLogpath + currentDate;

        if (::mkdir(folderPath.c_str(), S_IRWXU | S_IRGRP | S_IXGRP) && errno != EEXIST)
        {
            std::cerr << "Failed to create directory: " << folderPath << std::endl;
            return nullptr;
        }

        std::string sLogName = folderPath + "/" + moduleName + "_" + sLocaTime + ".log";

        int logszie = 5;
        int logCount = 3;
        m_maxFileSize = logszie * 1024 * 1024; // 默认最大文件大小为10MB
        auto sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(sLogName, m_maxFileSize, logCount, true);

        auto newLogger = std::make_shared<spdlog::logger>(moduleName, sink);
        newLogger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%L] [%t] [%s:%#] [%!] %v");
        newLogger->set_level(spdlog::level::trace);
        newLogger->flush_on(spdlog::level::warn);

        spdlog::register_logger(newLogger);
        m_Loggers[moduleName] = newLogger;

        newLogger->flush_on(spdlog::level::critical); // 只有在严重错误时才同步刷新
        spdlog::flush_every(std::chrono::seconds(1)); // 每隔一秒刷新一次

        return newLogger;
    }
    return it->second;
}

void LogManager::deleteOldLogs(int days)
{
    std::string logFolderPath = "./";

    std::vector<FolderInfo> folderInfos;

    DIR *dir = opendir(logFolderPath.c_str());
    if (!dir)
    {
        std::cout << "Log folder does not exist, creating: " << logFolderPath << std::endl;
        ::mkdir(logFolderPath.c_str(), S_IRWXU | S_IRGRP | S_IXGRP);
        dir = opendir(logFolderPath.c_str());
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr)
    {
        if (entry->d_type == DT_DIR && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0)
        {
            std::string folder_name = entry->d_name;
            std::string folderPath = logFolderPath + folder_name;

            struct stat fileInfo;
            if (stat(folderPath.c_str(), &fileInfo) == 0)
            {
                // 获取文件夹的创建时间
                time_t creationTime = fileInfo.st_ctime;
                folderInfos.push_back({folderPath, creationTime});
            }
            else
            {
                std::cerr << "Failed to get information for folder: " << folderPath << std::endl;
            }
        }
    }

    closedir(dir);

    // 排序
    std::sort(folderInfos.begin(), folderInfos.end(), [](const FolderInfo &a, const FolderInfo &b)
              { return a.creationTime < b.creationTime; });

    std::cout << "List of all folders by creation time:" << std::endl;
    for (const auto &folderInfo : folderInfos)
    {
        std::cout << "Path: " << folderInfo.path << ", Creation Time: " << ctime(&folderInfo.creationTime);
    }

    // 删除前days个文件夹
    for (int i = 0; i < days && i < folderInfos.size(); ++i)
    {
        std::string folderPath = folderInfos[i].path;
        removeDirectory(folderPath.c_str());
    }
}

void LogManager::removeDirectory(const char *dirPath)
{
    struct stat st;
    if (lstat(dirPath, &st) == -1)
    {
        perror("lstat");
        return;
    }

    if (S_ISDIR(st.st_mode))
    {
        DIR *dir = opendir(dirPath);
        if (dir == NULL)
        {
            perror("opendir");
            return;
        }

        char path[PATH_MAX];
        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL)
        {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            {
                continue;
            }

            snprintf(path, sizeof(path), "%s/%s", dirPath, entry->d_name);
            removeDirectory(path);
        }

        closedir(dir);

        if (rmdir(dirPath) == -1)
        {
            perror("rmdir");
            return;
        }

        printf("Directory %s deleted successfully.\n", dirPath);
    }
    else if (S_ISREG(st.st_mode))
    {
        if (remove(dirPath) == -1)
        {
            perror("remove");
            return;
        }
        printf("File %s deleted successfully.\n", dirPath);
    }
    else
    {
        printf("%s is of unknown file type.\n", dirPath);
    }
}

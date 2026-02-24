#pragma once

#include <unistd.h>
#include "math.h"
#include <mutex>
#include <string.h>
#include <string>
#include <sstream>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <chrono>
#include <vector>
#include <iomanip>

using namespace std;
using namespace std::chrono;
const std::array<const char*, 24> JOINT_NAMES = {
    "left_hip_pitch_joint",
    "left_hip_roll_joint",
    "left_hip_yaw_joint",
    "left_knee_joint",
    "left_ankle_pitch_joint",
    "left_ankle_roll_joint",

    "right_hip_pitch_joint",
    "right_hip_roll_joint",
    "right_hip_yaw_joint",
    "right_knee_joint",
    "right_ankle_pitch_joint",
    "right_ankle_roll_joint",

    "waist_joint",
    "left_shoulder_pitch_joint",
    "left_shoulder_roll_joint",
    "left_shoulder_yaw_joint",
    "left_elbow_pitch_joint",
    "left_elbow_yaw_joint",
    "right_shoulder_pitch_joint",
    "right_shoulder_roll_joint",
    "right_shoulder_yaw_joint",
    "right_elbow_pitch_joint",
    "right_elbow_yaw_joint",
    "head_joint"
};

#define LGHH_PI 3.1415926

#define DeleteObject(obj) \
    if (obj != nullptr)   \
    {                     \
        delete obj;       \
        obj = nullptr;    \
    }
#define DeleteArray(array) \
    if (array != nullptr)  \
    {                      \
        delete[] array;    \
        array = nullptr;   \
    }
#define DeleteVector(vector)              \
    while (vector.size() > 0)             \
    {                                     \
        delete vector[0];                 \
        vector.erase(vector.begin() + 0); \
    }

//
#define NotEmpty(obj)   \
    if (obj != nullptr) \
    obj

#define WIDTHSTEP(width, step) (((width + step - 1) / step) * step)

#define _COUNTOF(array) (sizeof(array) / sizeof(array[0]))

#define _PROPERTY(type, name, defaultvalue)                              \
public:                                                                  \
    virtual type Get##name() const { return m_##name; }                  \
    virtual void Set##name(type param##name) { m_##name = param##name; } \
                                                                         \
protected:                                                               \
    type m_##name = defaultvalue;

#define _PROPERTY_READONLY(type, name, defaultvalue)                     \
public:                                                                  \
    virtual type Get##name() { return m_##name; }                        \
                                                                         \
protected:                                                               \
    virtual void Set##name(type param##name) { m_##name = param##name; } \
    type m_##name = defaultvalue;

#define _PROPERTY_SETONLY(type, name, defaultvalue)                      \
public:                                                                  \
    virtual void Set##name(type param##name) { m_##name = param##name; } \
                                                                         \
protected:                                                               \
    virtual type Get##name() { return m_##name; }                        \
    type m_##name = defaultvalue;

//#define _PROPERTY_VECTOR(type, name, defaultvalue)                                                     \
//public:                                                                                                \
//    virtual int GetListCountOf##name() { return m_vct##name.size(); }                                  \
//    virtual void Add##name(type item) { m_vct##name.push_back(item); }                                 \
//    virtual type GetItemOf##name(int i)                                                                \
//    {                                                                                                  \
//        if (i < 0 || i >= m_vct##name.size())                                                          \
//        {                                                                                              \
//            return defaultvalue;                                                                       \
//        }                                                                                              \
//        return m_vct##name[i];                                                                         \
//    }                                                                                                  \
//    virtual void DeleteItemOf##name(int i)                                                             \
//    {                                                                                                  \
//        if (i >= 0 && i < m_vct##name.size())                                                          \
//            m_vct##name.erase(m_vct##name.begin() + i);                                                \
//    }                                                                                                  \
//    virtual void Swap##name(int i, int j)                                                              \
//    {                                                                                                  \
//        if (i >= 0 && i < m_vct##name.size() && j >= 0 && j < m_vct##name.size() && i != j)            \
//        {                                                                                              \
//            std::swap(m_vct##name[i], m_vct##name[j]);                                                 \
//        }                                                                                              \
//    }                                                                                                  \
//    virtual void Insert##name(int i, type item) { m_vct##name.insert(m_vct##name.begin() + i, item); } \
//    virtual bool UpdateItemOf##name(int i, type item)                                                  \
//    {                                                                                                  \
//        bool bRet = false;                                                                             \
//        if (i >= 0 && i < m_vct##name.size())                                                          \
//        {                                                                                              \
//            m_vct##name.erase(m_vct##name.begin() + i);                                                \
//            m_vct##name.insert(m_vct##name.begin() + i, item);                                         \
//            bRet = true;                                                                               \
//        }                                                                                              \
//        return bRet;                                                                                   \
//    }                                                                                                  \
//    virtual void Clear##name() { m_vct##name.clear(); }                                                \
//    virtual bool ContainsItemOf##name(type item)                                                       \
//    {                                                                                                  \
//        return std::find(m_vct##name.begin(), m_vct##name.end(), item) != m_vct##name.end();           \
//    }                                                                                                  \
//                                                                                                       \
//protected:                                                                                             \
//    vector<type> m_vct##name;

#define _PROPERTY_VECTOR(type, name, defaultvalue)                                   \
public:                                                                              \
    virtual int GetListCountOf##name() {                                             \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        return m_vct##name.size();                                                   \
    }                                                                                \
    virtual void Add##name(type item) {                                              \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        m_vct##name.push_back(item);                                                 \
    }                                                                                \
    virtual type GetItemOf##name(int i) {                                             \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (i < 0 || i >= m_vct##name.size()) {                                      \
            return defaultvalue;                                                     \
        }                                                                            \
        return m_vct##name[i];                                                       \
    }                                                                                \
    virtual void DeleteItemOf##name(int i) {                                          \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (i >= 0 && i < m_vct##name.size()) {                                      \
            m_vct##name.erase(m_vct##name.begin() + i);                              \
        }                                                                            \
    }                                                                                \
    virtual void Swap##name(int i, int j) {                                           \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (i >= 0 && i < m_vct##name.size() && j >= 0 && j < m_vct##name.size() && i != j) { \
            std::swap(m_vct##name[i], m_vct##name[j]);                               \
        }                                                                            \
    }                                                                                \
    virtual void Insert##name(int i, type item) {                                     \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (i >= 0 && i <= m_vct##name.size()) {                                     \
            m_vct##name.insert(m_vct##name.begin() + i, item);                        \
        }                                                                            \
    }                                                                                \
    virtual void UpdateItemOf##name(int i, type item) {                               \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (i >= 0) {                                                                \
            if (i < m_vct##name.size()) {                                            \
                m_vct##name[i] = item;                                               \
            } else {                                                                 \
                m_vct##name.resize(i + 1, defaultvalue);                             \
                m_vct##name[i] = item;                                               \
            }                                                                        \
        }                                                                            \
    }                                                                                \
    virtual void Set##name##Size(int n) {                                             \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        if (n >= 0) {                                    \
            m_vct##name.resize(n, defaultvalue);                                     \
        }                                                                            \
    }                                                                                \
    virtual void Clear##name() {                                                     \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        m_vct##name.clear();                                                         \
    }                                                                                \
    virtual bool ContainsItemOf##name(type item) {                                    \
        std::lock_guard<std::mutex> lock(m_mutex##name);                             \
        return std::find(m_vct##name.begin(), m_vct##name.end(), item) != m_vct##name.end(); \
    }                                                                                \
protected:                                                                           \
    std::vector<type> m_vct##name;                                                   \
    std::mutex m_mutex##name;




#define _PROPERTY_VECTOR_GETONLY(type, name, defaultvalue)             \
public:                                                                \
    virtual int GetListCountOf##name() { return m_vct##name.size(); }  \
    virtual type GetItemOf##name(int i)                                \
    {                                                                  \
        if (i < 0 || i >= m_vct##name.size())                          \
        {                                                              \
            return defaultvalue;                                       \
        }                                                              \
        return m_vct##name[i];                                         \
    }                                                                  \
    virtual void DeleteItemOf##name(int i)                             \
    {                                                                  \
        if (i >= 0 && i < m_vct##name.size())                          \
            m_vct##name.erase(m_vct##name.begin() + i);                \
    }                                                                  \
                                                                       \
protected:                                                             \
    virtual void Add##name(type item) { m_vct##name.push_back(item); } \
    vector<type> m_vct##name;

#define PROPERTY_REF(type, name)                                   \
public:                                                            \
    virtual type &get_##name##_ref() { return name##_; }           \
    virtual void set_##name(type param) { this->name##_ = param; } \
                                                                   \
protected:                                                         \
    type name##_{};
#define PROPERTY_VAL(type, name)                                   \
public:                                                            \
    virtual type get_##name() { return name##_; }                  \
    virtual void set_##name(type param) { this->name##_ = param; } \
                                                                   \
protected:                                                         \
    type name##_{};

#define _PROPERTY_MAP(key_type, value_type, name, default_value)                            \
public:                                                                                     \
    virtual int GetMapSizeOf##name() const { return m_map##name.size(); }                   \
    virtual bool ContainsKeyIn##name(key_type key) const                                    \
    {                                                                                       \
        return m_map##name.find(key) != m_map##name.end();                                  \
    }                                                                                       \
    virtual void AddOrSet##name(key_type key, value_type value)                            \
    {                                                                                       \
        m_map##name[key] = value;                                                           \
    }                                                                                       \
    virtual value_type GetItemOf##name(key_type key) const                                  \
    {                                                                                       \
        auto it = m_map##name.find(key);                                                    \
        if (it != m_map##name.end())                                                        \
        {                                                                                   \
            return it->second;                                                              \
        }                                                                                   \
        return default_value;                                                               \
    }                                                                                       \
    virtual void RemoveItemOf##name(key_type key)                                           \
    {                                                                                       \
        m_map##name.erase(key);                                                             \
    }                                                                                       \
    virtual void Clear##name() { m_map##name.clear(); }                                     \
    virtual void Swap##name(key_type key1, key_type key2)                                   \
    {                                                                                       \
        if (ContainsKeyIn##name(key1) && ContainsKeyIn##name(key2) && key1 != key2)         \
        {                                                                                   \
            std::swap(m_map##name[key1], m_map##name[key2]);                                \
        }                                                                                   \
    }                                                                                       \
    virtual bool UpdateItemOf##name(key_type key, value_type value)                         \
    {                                                                                       \
        if (ContainsKeyIn##name(key))                                                       \
        {                                                                                   \
            m_map##name[key] = value;                                                       \
            return true;                                                                    \
        }                                                                                   \
        return false;                                                                       \
    }                                                                                       \
    virtual const std::map<key_type, value_type> &Get##name() const { return m_map##name; } \
    virtual bool GetKeyValueByIndexOf##name(size_t idx, key_type& key, value_type& value) const \
    { \
        if (idx >= m_map##name.size()) return false; \
        auto it = m_map##name.begin(); \
        std::advance(it, idx); \
        key = it->first; \
        value = it->second; \
        return true; \
    } \
                                                                             \
protected:                                                                                  \
    protected : std::map<key_type, value_type> m_map##name;

static string GenerateUID()
{
    static std::mutex mutex;
    mutex.lock();
    static int n = 0;
    n = (n + 1) % 10000;
    mutex.unlock();

    time_t now = time(NULL);
    tm *ltm = localtime(&now);

    char timeString[48] = {0};
    sprintf(timeString, "%04d%02d%02d%02d%02d%02d%04d",
            1900 + ltm->tm_year,
            ltm->tm_mon + 1,
            ltm->tm_mday,
            ltm->tm_hour,
            ltm->tm_min,
            ltm->tm_sec,
            n);

    return (string)(timeString);
}

/// @brief 时间转成字符串
/// @param time 当前时间
/// @return 字符串
static string timeTostring(time_point<system_clock> time)
{
    auto t = system_clock::to_time_t(time);
    auto us = duration_cast<microseconds>(time.time_since_epoch()) % 1000000;
    std::tm *ptm = std::gmtime(&t);
    std::ostringstream oss;
    oss << std::put_time(ptm, "%Y-%m-%dT%H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(6) << us.count();
    oss << "Z";
    return oss.str();
}
// 字符串拆分
static std::vector<std::string> split(const std::string &str, char delimiter)
{
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);

    while (std::getline(tokenStream, token, delimiter))
    {
        tokens.push_back(token);
    }

    return tokens;
}
static int HexStringToInt(const char *str)
{
    int nRet = 0;

    int nLen = strlen(str);
    int n = 0, m = 1;

    while (n < nLen)
    {
        char ch = str[nLen - n - 1];
        if (ch >= '0' && ch <= '9')
        {
            nRet += (ch - '0') * m;
            m *= 16;
        }
        else if (ch >= 'a' && ch <= 'f')
        {
            nRet += (ch - 'a' + 10) * m;
            m *= 16;
        }
        else if (ch >= 'A' && ch <= 'F')
        {
            nRet += (ch - 'A' + 10) * m;
            m *= 16;
        }
        n++;
    }

    return nRet;
}

static bool IsFileExist(const char *lpszFile)
{
    bool bRet = false;
    if (access(lpszFile, 0) == 0)
    {
        bRet = true;
    }

    return bRet;
}

static bool IsFileWritable(const char *lpszFile)
{
    bool bRet = false;
    if (access(lpszFile, 4) == 0)
    {
        bRet = true;
    }

    return bRet;
}

static bool IsFileReadable(const char *lpszFile)
{
    bool bRet = false;
    if (access(lpszFile, 6) == 0)
    {
        bRet = true;
    }

    return bRet;
}

static bool IsFloatEquality(float a, float b)
{
    bool bEqual = false;

    if (fabs(a - b) < 0.00001)
    {
        bEqual = true;
    }

    return bEqual;
}

static bool IsDoubleEquality(double a, double b)
{
    bool bEqual = false;

    if (fabs(a - b) < 0.00001)
    {
        bEqual = true;
    }

    return bEqual;
}

static bool IsIntEquality(int a, int b)
{
    return a == b;
}

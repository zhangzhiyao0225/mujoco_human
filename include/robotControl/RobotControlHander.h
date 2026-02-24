#pragma once

#include <iostream>
#include <PublicDefine.h>
#include <chrono>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>
#include <array>

class RobotControlModule;
class RobotControlHander
{
private:
    /* data */
public:
    RobotControlHander(/* args */);
    ~RobotControlHander();

    void setModule(RobotControlModule* module);

    void GetMachineData();

    void SetMachineData();

    void StartThread();      
    
    void StopThread();       

private:
    void ThreadFunc(); 

    std::atomic<bool> running_{false};
    std::thread thread_;
    RobotControlModule *m_RobotControlModule = nullptr;
    int num = 0;
    uint64_t timestamp;
};

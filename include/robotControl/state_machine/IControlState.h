#pragma once

#include "robotControl/data_center/DataCenter.h"
#include "Sigleton.h"
#include <string>
#include <memory>

/**
 * @brief 控制状态抽象基类
 * 
 * 所有控制状态节点都需要继承此基类并实现相应的方法
 * 参考 joint_default.cpp 的实现方式
 */
class IControlState
{
public:
    IControlState(const std::string& state_name)
        : state_name_(state_name)
        , data_center_(DataCenterInstance)
    {
    }
    
    virtual ~IControlState() = default;

    /**
     * @brief 获取状态名称
     */
    const std::string& getStateName() const { return state_name_; }

    /**
     * @brief 构造方法（在创建状态对象后调用）
     * 用于初始化状态对象的基本属性
     */
    virtual void Construct() {}

    /**
     * @brief 初始化方法（进入状态时调用）
     * 用于加载配置、初始化变量、安全检查等
     * @param config_path YAML配置文件路径
     */
    virtual void Init(const std::string& config_path) = 0;

    /**
     * @brief 执行方法（状态运行期间每周期调用）
     * 用于执行状态的主要逻辑，如轨迹规划、控制算法等
     */
    virtual void Execute() = 0;

    /**
     * @brief 输出方法（状态运行期间每周期调用）
     * 用于将计算结果写入数据中心
     */
    virtual void Output() = 0;

    /**
     * @brief 尝试进入状态
     * @return true 如果允许进入，false 如果不允许
     */
    virtual bool TryEnter() { return true; }

    /**
     * @brief 尝试退出状态
     * @return true 如果允许退出，false 如果不允许
     */
    virtual bool TryExit() { return true; }

    /**
     * @brief 退出后处理（退出状态时调用）
     * 用于清理资源、保存状态等
     */
    virtual void AfterExit() {}

protected:
    std::string state_name_;  // 状态名称
    std::shared_ptr<DataCenter> data_center_;  // 数据中心指针（子类可以通过构造函数传入）
};

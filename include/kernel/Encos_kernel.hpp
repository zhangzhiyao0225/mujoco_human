/**
 * @file Encos_kernel.hpp
 * @author zishun zhou (zhouzishun@mail.zzshub.cn)
 * @brief Bitbot Encos kernel header file
 * @details Bitbot Encos kernel header file, used to manage the kernel and handle the kernel events.
 * @copyright Copyright (c) 2025
 *
 */
#pragma once
#include <string>
#include <iostream>
#include <optional>

#include "Joint_AutoZero.hpp"
#include "bus/Encos_bus.h"
#include "bitbot_kernel/kernel/kernel.hpp"
#include "bitbot_kernel/devui/devnotifierinst.h"

#define FUNCTION_AUTO_ZERO 0
#define FUNCTION_INIT_EC 1 // TODO: debug

namespace bitbot
{
    /// @brief Bitbot Encos 内核事件类型，继承自EventId
    enum class EncosKernelEvent : EventId
    {
        POWER_ON = 200,
        START_RESET_ZERO,
        STOP_RESET_ZERO,

        // XKY: TEST
        VeloxIncrease = 501,
        VeloxDecrease = 502,
        ResetZero = 503,
    };

    /// @brief Bitbot Encos 内核状态类型，继承自StateId
    enum class EncosKernelState : StateId
    {
        POWER_ON_FINISH = 100,
        AUTO_ZEROING,
        // XKY: TEST
        TEST_CTRL,
    };

    /**
     * @brief Bitbot Encos 内核类型，继承自KernelTpl
     * @details Bitbot Encos 内核类型，继承自KernelTpl， 用于处理Bitbot状态机相关的事件。
     * 关于Bitbot内核的详细信息请参阅https://bitbot.lmy.name/docs/bitbot-kernel-intro
     *
     * @tparam UserData 用户自定义数据类型，该类型将在内核运行时回调函数中传递给用户。
     */
    template <typename UserData>
    class EncosKernel : public KernelTpl<EncosKernel<UserData>, EncosBus, UserData>
    {
    public:
        /**
         * @brief 创建一个EncosKernel对象
         * @details BitbotEncos使用和Bitbot内核相同的编程模型，
         * 关于该编程模型的详细信息请参阅https://bitbot.lmy.name/docs/bitbot-programming
         * @param config_file 配置文件路径，关于配置文件的信息请参阅配置文件章节。//TODO: add hyperlink to config file
         */

        // EncosKernel()
        //     : KernelTpl<EncosKernel<UserData>, EncosBus, UserData>()
        // {
        // }

        EncosKernel(const std::string &config_file)
            : KernelTpl<EncosKernel<UserData>, EncosBus, UserData>(config_file)
        {
        }

        bool Startup(const std::string &config_file)
        {
            if (!KernelTpl<EncosKernel<UserData>, EncosBus, UserData>::Startup())
            {
                return false;
            }
            const auto &ethercatparam = cfg::ConfigManager::Instance().GetEthercatParam(0);
            this->run_period = 1e6 / cfg::ConfigManager::Instance().Frequency();

            this->is_init = this->busmanager_.Init();
            this->kernel_config_data_.stop_flag = !this->is_init;

#if FUNCTION_INIT_EC

#endif
            // std::vector<Encos_CANBusDevice *> dev = this->busmanager_.get_CAN_Devices();
            // std::vector<EncosJoint *> joints;
            // for (auto &device : dev)
            // {
            //     EncosJoint *joint = dynamic_cast<EncosJoint *>(device);
            //     if (joint != nullptr)
            //     {
            //         // joint->RegisterNotifier(ui::DeviceNotifier::Instance().GetNotifier());
            //         joints.push_back(joint);
            //     }
            // }

            // KernelRegisterEvent("robot_as_zero", static_cast<EventId>(KernelEvent::ROBOT_MARK_AS_ZERO), [this](EventValue, UserData &) -> std::optional<StateId>
            // {
            //   this->busmanager_.MarkAsZero(5);
            //   return std::nullopt;
            // });

            // KernelRegisterEvent("robot_ctl_cmd", static_cast<EventId>(KernelEvent::ROBOT_CTL_CMD), [this](EventValue, UserData &) -> std::optional<StateId>
            // {
            //   this->busmanager_.CtlCmd(5);
            //   return std::nullopt;
            // });

            this->KernelRegisterEvent("power_on", static_cast<EventId>(EncosKernelEvent::POWER_ON), [this](EventValue, UserData &)
                                      {
                    this->logger_->info("joints power on");
                    this->busmanager_.PowerOnDevice();
                    this->logger_->info("joints power on finished");
                    return static_cast<StateId>(EncosKernelState::POWER_ON_FINISH); }, false);
#if (FUNCTION_AUTO_ZERO == 1)
            this->joint_auto_zero__ = new JointAutoZero(EncosKernel_node.child("zero"), static_cast<double>(1.0 / static_cast<double>(bus_freq)), this->logger_, joints);
            this->KernelRegisterEvent("start_reset_zero", static_cast<EventId>(EncosKernelEvent::START_RESET_ZERO), [this](EventValue e, UserData &d)
                                      {
                if (e == static_cast<bitbot::EventValue>(bitbot::KeyboardEvent::Down))
                    return std::optional<StateId>();

                bool ok = this->joint_auto_zero__->StartReset(this->kernel_runtime_data_.periods_count);
                if (ok)
                {
                    this->logger_->info("JointAutoZero: start reset zero");
                    return std::optional<StateId>(static_cast<StateId>(EncosKernelState::AUTO_ZEROING));
                }
                else
                {
                    this->logger_->error("JointAutoZero: start reset zero failed");
                    return std::optional<StateId>();
                } });

            this->KernelRegisterEvent("stop_reset_zero", static_cast<EventId>(EncosKernelEvent::STOP_RESET_ZERO), [this](EventValue e, UserData &d)
                                      {
                if (e == static_cast<bitbot::EventValue>(bitbot::KeyboardEvent::Down))
                    return std::optional<StateId>();

                bool ok = this->joint_auto_zero__->StopReset();
                if (ok)
                {
                    this->logger_->info("JointAutoZero: stop reset zero");
                    return std::optional<StateId>(static_cast<StateId>(KernelState::IDLE));
                }
                else
                {
                    this->logger_->error("JointAutoZero: stop reset zero failed");
                    return std::optional<StateId>();
                } });

            this->KernelRegisterState("auto zeroing", static_cast<StateId>(EncosKernelState::AUTO_ZEROING),
                                      [this](const bitbot::KernelInterface &kernel, ExtraData &extra_data, UserData &user_data)
                                      {
                                          this->logger_->info("JointAutoZero: auto zeroing");
                                          int res = this->joint_auto_zero__->ResetState(this->kernel_runtime_data_.periods_count);
                                          if (res == 0)
                                          {
                                              return std::optional<StateId>(static_cast<StateId>(KernelState::IDLE));
                                          }

                                          return std::optional<StateId>();
                                      },
                                      {static_cast<EventId>(EncosKernelEvent::START_RESET_ZERO), static_cast<EventId>(EncosKernelEvent::STOP_RESET_ZERO), static_cast<EventId>(KernelState::IDLE)});

            this->KernelRegisterState("power on finish", static_cast<StateId>(EncosKernelState::POWER_ON_FINISH),
                                      [this](const bitbot::KernelInterface &kernel, ExtraData &extra_data, UserData &user_data)
                                      { return std::nullopt; },
                                      {static_cast<EventId>(KernelEvent::START), static_cast<EventId>(EncosKernelEvent::START_RESET_ZERO)});

            this->InjectEventsToState(static_cast<StateId>(KernelState::IDLE), {static_cast<EventId>(EncosKernelEvent::START_RESET_ZERO),
                                                                                static_cast<EventId>(EncosKernelEvent::ResetZero)});

#else
            this->KernelRegisterState("power on finish", static_cast<StateId>(EncosKernelState::POWER_ON_FINISH),
                                      [this](const bitbot::KernelInterface &kernel, ExtraData &extra_data, UserData &user_data)
                                      { return std::nullopt; },
                                      {static_cast<EventId>(KernelEvent::START)});

            // this->InjectEventsToState(static_cast<StateId>(KernelState::IDLE), {
            //     static_cast<EventId>(EncosKernelEvent::ROBOT_MARK_AS_ZERO),
            //     static_cast<EventId>(EncosKernelEvent::ROBOT_CTL_CMD)} );

#endif
            this->InjectEventsToState(static_cast<StateId>(KernelState::IDLE), {static_cast<EventId>(EncosKernelEvent::POWER_ON)});

            this->PrintWelcomeMessage(); // MUST PRIENT WELCOME MESSAGE!!!!!!
            return true;
        }
        /**
         * @brief 析构函数
         *
         */
        ~EncosKernel()
        {
            if (this->joint_auto_zero__ != nullptr)
                delete this->joint_auto_zero__;
            std::cout << "\033[32mGood bye from Bitbot Encos. Make Bitbot Everywhere! \033[0m" << std::endl;
        }

    protected:
        /**
         * @brief 内核开始运行
         * @details 内核开始运行，开发者可以在该函数中实现自己的内核启动逻辑。
         *
         */
        void doStart()
        {
            this->logger_->info("EncosKernel Start");
        }

        /**
         * @brief 内核运行函数
         * @details 内核运行函数，开发者可以在该函数中实现自己的内核运行逻辑。
         *
         */
        void doRun()
        {
            // init bus
            // loop
            if (this->is_init)
            {
                this->logger_->info("kernel start running");
            }

            std::chrono::high_resolution_clock::time_point start_time = std::chrono::high_resolution_clock::now();
            std::chrono::high_resolution_clock::time_point last_time = start_time;
            std::chrono::high_resolution_clock::time_point end_time = start_time;

            constexpr float ns_to_ms = 1 / 1e6;
            constexpr float ms_to_ms = 1 / 1e3;
            constexpr float s_to_ms = 1e3;

            while (!this->kernel_config_data_.stop_flag)
            {
                start_time = std::chrono::high_resolution_clock::now();
                this->kernel_runtime_data_.periods_count++;
                this->kernel_runtime_data_.period = std::chrono::duration_cast<std::chrono::microseconds>(start_time - last_time).count() * ms_to_ms;
                last_time = start_time;

                if (this->busmanager_.ErrorFlag)
                {
                    this->logger_->error("Error occurred, Bitbot Encos kernel is stopping!");
                    this->kernel_config_data_.stop_flag = true;
                    std::this_thread::sleep_for(std::chrono::milliseconds(500));
                    break;
                }
                this->HandleEvents();

#if FUNCTION_INIT_EC
                this->KernelLoopTask();

                this->KernelPrivateLoopEndTask();
#endif
                end_time = std::chrono::high_resolution_clock::now();

                auto time_cost = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
                this->kernel_runtime_data_.process_time = std::chrono::duration_cast<std::chrono::microseconds>(time_cost).count() * ms_to_ms;

                auto sleep_time = std::chrono::microseconds(this->run_period) - time_cost; //-60为了修正一些误差
                if (sleep_time > std::chrono::microseconds(0)) [[likely]]
                {
                    std::this_thread::sleep_for(sleep_time);
                }
                else
                {
                    if (this->kernel_runtime_data_.periods_count > 1000) [[likely]]
                        this->logger_->warn("program time out!");
                }
            }
        }

    private:
        void PrintWelcomeMessage()
        {
            std::string line0 = "\033[32m================================================================================== \033[0m";
            std::string line1 = "\033[32m|| BBBB   III  TTTTT  BBBB    OOO   TTTTT     EEEEE  N   N   CCCC   OOO    SSSS  ||\033[0m";
            std::string line2 = "\033[32m|| B   B   I     T    B   B  O   O    T       E      NN  N  C      O   O  S      ||\033[0m";
            std::string line3 = "\033[32m|| BBBB    I     T    BBBB   O   O    T       EEEEE  N N N  C      O   O   SSS   ||\033[0m";
            std::string line4 = "\033[32m|| B   B   I     T    B   B  O   O    T       E      N  NN  C      O   O       S ||\033[0m";
            std::string line5 = "\033[32m|| BBBB   III    T    BBBB    OOO     T       EEEEE  N   N   CCCC   OOO    SSSS  ||\033[0m";
            std::string line6 = "\033[32m===================================================================================\033[0m";

            std::cout << std::endl
                      << std::endl;
            std::cout << "\033[31mWelcome to use Bitbot Encos. Make Bitbot Everywhere! \033[0m" << std::endl;
            std::cout << line0 << std::endl;
            std::cout << line1 << std::endl;
            std::cout << line2 << std::endl;
            std::cout << line3 << std::endl;
            std::cout << line4 << std::endl;
            std::cout << line5 << std::endl;
            std::cout << line6 << std::endl
                      << std::endl;
        }
        // function
    private:
        bool is_init;
        int run_period; // run period in micro second

        JointAutoZero *joint_auto_zero__ = nullptr; // joint auto zero class
    };
};

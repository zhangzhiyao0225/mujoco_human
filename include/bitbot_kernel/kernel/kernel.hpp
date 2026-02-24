/**
 * @file kernel.hpp
 * @author MY
 * @brief kernel是模板类，提供核心API，使用CRTP编程方式，
 *        需要用户继承并提供相应函数接口的具体实现。
 * @version 0.1
 * @date 2021-11-23
 *
 * @copyright Copyright (c) OWheelRobotics 2021
 *
 */

#pragma once

#include "bitbot_kernel/kernel/kernel_data.hpp"
#include "bitbot_kernel/kernel/kernel_interface.hpp"
#include "bitbot_kernel/kernel/kernel_file_logger.hpp"

#include "cfg/cfgparser.h"
#include "cfg/cfgmgr.h"

#include "bitbot_kernel/bus/bus_manager.hpp"
#include "bitbot_kernel/device/device_factory.hpp"
#include "bitbot_kernel/utils/assert.h"
#include "bitbot_kernel/utils/time_func.h"
#include "bitbot_kernel/utils/cpu_affinity.h"
#include "bitbot_kernel/utils/logger.h"

#include "fmt/format.h"
#include "glaze/glaze.hpp"

#include <math.h>
#include <time.h>
#include <stdint.h>
#include <sys/stat.h>
#include <fstream>
#include <filesystem>
#include <vector>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <concepts>

namespace bitbot
{
    enum class KernelEvent : EventId
    {
        STOP,
        START,
        ENABLE_RECORD,
    };

    enum class KernelState : StateId
    {
        IDLE,
        STOPPED
    };

    class BackPublisher;
    class BackSubscriber;
    /**
     * @brief Kernel模板类
     *
     * @tparam DerivedT
     */
    template <typename DerivedT, typename BusManagerT, typename UserData>
    class KernelTpl
    {
        DerivedT &derived()
        {
            return static_cast<DerivedT &>(*this);
        }

    public:
        using ConfigFunc = std::function<void(const BusManagerT &, UserData &)>;
        using FinishFunc = std::function<void(UserData &)>;
        using EventFunc = std::function<std::optional<StateId>(bitbot::EventValue, UserData &)>;

        using StateFunc = std::function<std::optional<StateId>(const bitbot::KernelInterface &, bitbot::ExtraData &, UserData &)>;

        // KernelTpl()
        //     : logger_(Logger().ConsoleLogger()), kernel_interface_(&kernel_config_data_, &kernel_runtime_data_), parser_(std::make_unique<ConfigParser>())
        // {
        // }

        KernelTpl(const std::string &config_file)
            : logger_(Logger().ConsoleLogger()), config_file_(config_file), kernel_interface_(&kernel_config_data_, &kernel_runtime_data_), parser_(std::make_unique<ConfigParser>())
        {
            // 解析文件节点
            derived().Startup(config_file);
        }

    protected:
        bool Startup()
        {
            if (config_file_.empty())
            {
                std::cout << "config file is empty" << std::endl;
                return false;
            }

            busmanager_.Configure(config_file_);

            //       BackSubscriberInitParam pa;
            //     pa.participantName = "Participant_subscriber";
            //     pa.topicName = "RobotControlCommandTopic";
            //     pa.typeName = "RobotControlCommand";
            // //    pa.topicDataType = new RobotControlCommandPubSubType;
            //      ::eprosima::fastdds::dds::DataReaderQos rqos = ::eprosima::fastdds::dds::DATAREADER_QOS_DEFAULT;
            //      rqos.reliability().kind = ::eprosima::fastdds::dds::ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
            //      rqos.history().kind = ::eprosima::fastdds::dds::HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
            //      rqos.history().depth = 1;
            //      pa.subQos.rq = &rqos;

            // backend_->Build(Backend::Role_Subscriber, &pa);

            this->backend_ = std::make_unique<Backend>();
            if (backend_port_)
            {
                backend_->SetPort(backend_port_);
            }
            backend_->RegisterSettingsFile(backend_settings_file_);

            KernelRegisterEvent("stop", static_cast<EventId>(KernelEvent::STOP), [this](EventValue, UserData &) -> std::optional<StateId>
                                {
        this->kernel_config_data_.stop_flag = true;
        return static_cast<StateId>(KernelState::STOPPED); }, true);

            KernelRegisterEvent("enable_record", static_cast<EventId>(KernelEvent::ENABLE_RECORD), [this](EventValue, UserData &) -> std::optional<StateId>
                                {
        this->kernel_config_data_.record_log_flag = true;
        this->runtime_data_logger_->Enable();
        return std::nullopt; }, true);
            KernelRegisterEvent("start", static_cast<EventId>(KernelEvent::START), [this](EventValue evalue, UserData &) -> std::optional<StateId>
                                {
        if(evalue == static_cast<EventValue>(KeyboardEvent::Up))
        {
          accessor::AdoStart(this->derived());
          return this->user_first_state_.value();
        }
        else
          return std::nullopt; });

            KernelRegisterState("kernel_idle", static_cast<StateId>(KernelState::IDLE),
                                [this](const bitbot::KernelInterface &kernel, ExtraData &extra_data, UserData &user_data)
                                { return std::nullopt; },
                                {
                                    static_cast<EventId>(KernelEvent::STOP),
                                    static_cast<EventId>(KernelEvent::START),
                                    static_cast<EventId>(KernelEvent::ENABLE_RECORD),
                                });
            KernelRegisterState("kernel_stopped", static_cast<StateId>(KernelState::STOPPED),
                                [this](const bitbot::KernelInterface &kernel, ExtraData &extra_data, UserData &user_data)
                                { return std::nullopt; },
                                {});

            return true;
        }

    public:
        void Stop()
        {
            this->kernel_config_data_.stop_flag = true;
            UpdateCurrentState(static_cast<StateId>(KernelState::STOPPED));
        }

        bool SetPublisher(std::shared_ptr<BackPublisher> publisher)
        {
            if (backend_ != nullptr)
            {
                return backend_->SetPublisher(publisher);
            }

            return false;
        }

        bool SetSubscriber(std::shared_ptr<BackSubscriber> subscriber)
        {
            if (backend_ != nullptr)
            {
                return backend_->SetSubscriber(subscriber);
            }

            return false;
        }

        ~KernelTpl()
        {
        }

        void RegisterExtraDataHeaders(const std::vector<std::string> &extra_data_headers)
        {
            extra_data_headers_ = extra_data_headers;
            extra_data_.resize(extra_data_headers_.size());
        }

        void RegisterConfigFunc(ConfigFunc func)
        {
            config_func_ = func;
        }

        void RegisterFinishFunc(FinishFunc func)
        {
            finish_func_ = func;
        }

        void RegisterEvent(std::string name, EventId id, EventFunc func, bool always_enabled = false)
        {
            bitbot_assert(events_name_id_map_.find(name) == events_name_id_map_.end(), fmt::format("event name: {} has exist", name));
            bitbot_assert(events_.find(id) == events_.end(), fmt::format("event id: {} has exist", id));
            if (id < 1000)
            {
                logger_->warn("user defined event: {} id: {} less than 1000", name, id);
            }

            doRegisterEvent(name, id, func, always_enabled);
        }

        void SetFirstState(StateId id)
        {
            user_first_state_ = id;
        }

        void RegisterState(std::string name, StateId id, StateFunc func, std::vector<EventId> events)
        {
            bitbot_assert(states_name_id_map_.find(name) == states_name_id_map_.end(), fmt::format("state name: {} has exist", name));
            bitbot_assert(states_.find(id) == states_.end(), fmt::format("state id: {} has exist", id));
            if (id < 1000)
            {
                logger_->warn("user defined state: {}, id: {} should larger than 1000", name, id);
            }

            doRegisterState(name, id, func, events);
        }

        // GenerateHeaders()、RegenerateStatesAccessibalEvents()：数据初始化；
        // 创建日志记录器 runtime_data_logger_；
        // 配置 backend_ 相关状态、事件；
        // 回调用户提供的 config_func_（比如用于传入 user_data_、配置总线）；
        // 断言检查是否设置了第一个状态；
        // 设定当前状态为 IDLE；
        // 调用了核心：accessor::AdoRun(this->derived())；
        // 调用 finish_func_ 完成回调。
        void Run()
        {
            GenerateHeaders();
            RegenerateStatesAccessibalEvents();
            this->runtime_data_logger_ = std::make_unique<KernelFileLogger>(runtime_data_logger_filename_, csv_headers_);
            backend_->SetMonitorHeaders(monitor_headers_json_str_);
            std::vector<std::pair<StateId, std::string>> states_list;
            for (auto &state : states_)
            {
                states_list.push_back(std::pair<StateId, std::string>(state.first, state.second.name));
            }
            backend_->SetStatesList(states_list);
            backend_->SetEventsMap(&events_name_id_map_);

            if (config_func_)
                config_func_(busmanager_, user_data_);

            bitbot_assert(user_first_state_.has_value(), "User's first state is empty. Need invoke SetFirstState(StateId id).");
            bitbot_assert(states_.find(user_first_state_.value()) != states_.end(), "The id of first state is invalid.");

            UpdateCurrentState(static_cast<StateId>(KernelState::IDLE));
            // current_state_ = &states_.at(static_cast<StateId>(KernelState::IDLE));

            accessor::AdoRun(this->derived());

            if (finish_func_)
                finish_func_(user_data_);
        }

    protected:
        void KernelLoopTask()
        {
            busmanager_.ReadBus();

            if (backend_->ProcSubscriberEvent(busmanager_.GetAllDevices()) != RC_Ok)
            {
                auto res = current_state_->func(kernel_interface_, extra_data_, user_data_);
                if (res.has_value())
                {
                    UpdateCurrentState(static_cast<StateId>(res.value()));
                }
            }

            busmanager_.WriteBus();
        }

        /**
         * @brief kernel内部任务，记录数据，更新后端数据。
         *
         */
        void KernelPrivateLoopEndTask()
        {
            auto start = std::chrono::high_resolution_clock::now();
            UpdateRuntimeData();
            UserData toReport;
            busmanager_.GetRuntimeData(toReport);
            backend_->PushData(std::move(toReport));
            backend_->SetMonitorData(monitor_data_);

            // write to local file
            if (kernel_config_data_.record_log_flag)
            {
                runtime_data_logger_->Write(monitor_data_);
            }

            auto end = std::chrono::high_resolution_clock::now();
            kernel_runtime_data_.kernel_task_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / 1e6;
        }

        void UpdateRuntimeData()
        {
            kernel_runtime_data_.Update();
            busmanager_.UpdateRuntimeData();

            monitor_data_.clear();
            monitor_data_.insert(monitor_data_.end(),
                                 kernel_runtime_data_.MonitorData().begin(), kernel_runtime_data_.MonitorData().end());
            monitor_data_.insert(monitor_data_.end(),
                                 busmanager_.MonitorData().begin(), busmanager_.MonitorData().end());
            monitor_data_.insert(monitor_data_.end(),
                                 extra_data_.begin(), extra_data_.end());
        }

        void GenerateHeaders()
        {
            // csv headers
            csv_headers_.clear();

            csv_headers_.insert(csv_headers_.end(),
                                kernel_runtime_data_.MonitorHeader().begin(), kernel_runtime_data_.MonitorHeader().end());
            csv_headers_.insert(csv_headers_.end(),
                                busmanager_.DevicesCSVHeaders().begin(), busmanager_.DevicesCSVHeaders().end());
            csv_headers_.insert(csv_headers_.end(),
                                extra_data_headers_.begin(), extra_data_headers_.end());

            // monitor headers
            MonitorHeader header;
            header.kernel = kernel_runtime_data_.MonitorHeader();
            header.bus = busmanager_.MonitorHeader();
            header.extra = extra_data_headers_;

            monitor_headers_json_str_ = glz::write_json(header);
        }

        inline void UpdateCurrentState(StateId s)
        {
            this->kernel_runtime_data_.state = s;
            current_state_ = &(states_.find(s)->second);
        }

        inline void HandleEvent(const std::pair<EventId, EventValue> &event)
        {
            logger_->trace("event: {}, value: {}", events_.at(event.first).name, event.second);
            if (auto e = current_state_->accessibal_events.find(event.first); e != current_state_->accessibal_events.end())
            {
                if (auto res = e->second->func(event.second, user_data_); res.has_value())
                {
                    auto value = res.value();
                    UpdateCurrentState(value);
                    //          this->kernel_runtime_data_.state = value;
                    //          current_state_ = &(states_.find(value)->second);
                }
            }
        }

        void HandleEvents()
        {
            static std::vector<std::pair<EventId, EventValue>> events;
            static std::pair<EventId, EventValue> event;
            while (backend_->GetEvent(events))
            {
                for (auto &e : events)
                {
                    // logger_->debug("backend event: {}", e.first);
                    this->HandleEvent(e);
                }
            }
            while (!kernel_runtime_data_.events_queue_.empty())
            {
                this->HandleEvent(kernel_runtime_data_.events_queue_.front());
                kernel_runtime_data_.events_queue_.pop();
            }
        }

        inline void doRegisterEvent(const std::string &name, EventId id, EventFunc func, bool always_enabled = false)
        {
            events_.insert(std::pair<uint32_t, Event>(id, {.id = id, .name = name, .func = func}));
            events_name_id_map_.insert(std::pair<std::string, EventId>(name, id));
            if (always_enabled)
            {
                always_enabled_events_.emplace_back(id);
            }
        }

        void KernelRegisterEvent(std::string name, EventId id, EventFunc func, bool always_enabled = false)
        {
            bitbot_assert(events_name_id_map_.find(name) == events_name_id_map_.end(), fmt::format("event name: {} has exist", name));
            bitbot_assert(events_.find(id) == events_.end(), fmt::format("event id: {} has exist", id));
            if (id > 1000)
            {
                logger_->warn("kernel defined event: {} id: {} should less than 1000", name, id);
            }

            doRegisterEvent(name, id, func, always_enabled);
        }

        void doRegisterState(std::string name, StateId id, StateFunc func, std::vector<EventId> events)
        {
            std::unordered_map<EventId, Event *> accessibal_events;
            for (auto event : events)
            {
                auto event_it = events_.find(event);
                bitbot_assert(event_it != events_.end(), fmt::format("unkown event id: {}", event));
                accessibal_events.insert(std::pair<EventId, Event *>(event_it->first, &(event_it->second)));
            }

            states_.insert(std::pair<StateId, State>(id, {.id = id,
                                                          .name = name,
                                                          .func = func,
                                                          .accessibal_events = accessibal_events}));
            states_name_id_map_.insert(std::pair<std::string, StateId>(name, id));
        }

        void KernelRegisterState(std::string name, StateId id, StateFunc func, std::vector<EventId> events)
        {
            bitbot_assert(states_name_id_map_.find(name) == states_name_id_map_.end(), fmt::format("state name: {} has exist", name));
            bitbot_assert(states_.find(id) == states_.end(), fmt::format("state id: {} has exist", id));
            if (id > 1000)
            {
                logger_->warn("kernel defined state: {}, id: {} should less than 1000", name, id);
            }

            doRegisterState(name, id, func, events);
        }

        void InjectEventsToState(StateId state_id, std::vector<EventId> events_id)
        {
            auto state = states_.find(state_id);
            if (state != states_.end())
            {
                for (auto event_id : events_id)
                {
                    auto event_it = events_.find(event_id);
                    bitbot_assert(event_it != events_.end(), fmt::format("unkown event id: {}", event_id));
                    state->second.accessibal_events.insert(std::pair<uint32_t, Event *>(event_it->first, &(event_it->second)));
                }
            }
        }

        void RegenerateStatesAccessibalEvents()
        {
            for (auto &state : states_)
            {
                if (state.first != static_cast<StateId>(KernelState::IDLE))
                {
                    InjectEventsToState(state.first, always_enabled_events_);
                }
            }
        }

    public:
        void EmitEvent(EventId id, EventValue value)
        {
            kernel_runtime_data_.events_queue_.emplace(std::pair<EventId, EventValue>(id, value));
        }

        struct Event
        {
            EventId id;
            EventValue value = 0;
            std::string name;
            EventFunc func;
        };

        struct State
        {
            StateId id;
            std::string name;
            StateFunc func;
            std::unordered_map<EventId, Event *> accessibal_events;
        };

        struct MonitorHeader
        {
            std::vector<std::string> kernel;
            BusMonitorHeader bus;
            std::vector<std::string> extra;

            struct glaze
            {
                using T = MonitorHeader;
                static constexpr auto value = glz::object(
                    "kernel", &T::kernel,
                    "bus", &T::bus,
                    "extra", &T::extra);
            };
        };

        Logger::Console logger_;
        std::string config_file_;

        /**
         * @brief kernel数据
         */
        KernelConfigData kernel_config_data_;
        KernelRuntimeData kernel_runtime_data_;

        UserData user_data_;

        std::unordered_map<StateId, State> states_;
        std::unordered_map<EventId, Event> events_;
        std::unordered_map<std::string, StateId> states_name_id_map_;
        std::unordered_map<std::string, EventId> events_name_id_map_;
        State *current_state_ = nullptr;
        std::optional<StateId> user_first_state_;
        std::vector<EventId> always_enabled_events_;

        std::vector<std::string> extra_data_headers_;
        std::vector<Number> extra_data_;

        std::string monitor_headers_json_str_;
        std::vector<std::string> csv_headers_;
        std::vector<Number> monitor_data_;

        std::string logger_path_;
        int backend_port_ = 0;
        std::string backend_settings_file_;
        std::string runtime_data_logger_filename_;
        std::unique_ptr<KernelFileLogger> runtime_data_logger_;

        ConfigFunc config_func_ = nullptr;
        FinishFunc finish_func_ = nullptr;

        KernelInterface kernel_interface_;

        std::unique_ptr<ConfigParser> parser_ = nullptr;

        /**
         * @brief 总线设备管理
         */
        BusManagerT busmanager_;

        std::unique_ptr<Backend> backend_ = nullptr;

    private:
        struct accessor : DerivedT
        {
            static void AdoRun(DerivedT &derived)
            {
                void (DerivedT::*fn_dorun)() = &accessor::doRun;
                return (derived.*fn_dorun)();
            }

            static void AdoStart(DerivedT &derived)
            {
                void (DerivedT::*fn_dostart)() = &accessor::doStart;
                return (derived.*fn_dostart)();
            }
        };
    };
}

#pragma once

#include "declarations/types.h"
#include "cfg/cfgmgr.h"
#include "cfg/cfgparser.h"
#include "bitbot_kernel/utils/logger.h"

#include "glaze/glaze.hpp"

#include <pugixml.hpp>

#include <string>
#include <memory>
#include <vector>

// namespace kernel
// {
//     struct OnNotifier;
// }

class RobotData;

namespace bitbot
{
    enum class BasicDeviceType : uint32_t
    {
        NONE = 0,
        MOTOR,
        IMU,
        SENSOR,
        FORCE_SENSOR,
        CONTACT_SENSOR,
        POSITION_SENSOR,
        USER_DEFINE = 10000
    };
    // enum class DeviceType : uint32_t
    // {
    //   NONE = 0,
    //   MOTOR = 1000,
    //   MOTOR_ELMO,
    //   MOTOR_ELMO_SIMPLIFY,
    //   MOTOR_COPPELIASIM,
    //   MOTOR_SPECIAL_POSEIDON_ELBOW,
    //   IMU = 2000,
    //   IMU_MTI300,
    //   IMU_OPTIC,
    //   FORCE_SENSOR = 3000,
    //   FORCE_SRI6D
    // };

    struct DeviceMonitorHeader
    {
        std::string name;
        std::string type;
        std::vector<std::string> headers;

        struct glaze
        {
            using T = DeviceMonitorHeader;
            static constexpr auto value = glz::object(
                "name", &T::name,
                "type", &T::type,
                "headers", &T::headers);
        };
    };

    class Device
    {
    public:
        Device(const cfg::ConfigDeviceBaseParam &param)
            : logger_(Logger().ConsoleLogger())
        {
            id_ = param.dev_id;
            name_ = param.dev_name;
            type_name_ = param.dev_type;
            model_id_ = param.model_id;
            flags_ = param.flags;
            zero_bias_rad_ = param.zero_bias;

            monitor_header_.name = name_;
            monitor_header_.type = type_name_;
        }

        Device(const pugi::xml_node &device_node)
            : logger_(Logger().ConsoleLogger())
        {
            ConfigParser::ParseAttribute2ui(id_, device_node.attribute("id"));
            ConfigParser::ParseAttribute2s(type_name_, device_node.attribute("type"));
            ConfigParser::ParseAttribute2s(name_, device_node.attribute("name"));

            auto sid = device_node.attribute("slave_id");
            if (!sid.empty())
            {
                ConfigParser::ParseAttribute2ui(slave_id_, sid);
            }

            auto mid = device_node.attribute("model_id");
            if (!mid.empty())
            {
                ConfigParser::ParseAttribute2ui(model_id_, mid);
            }
            else
            {
                model_id_ = id_;
            }

            auto zero_alias_rad = device_node.attribute("zero_alias_rad");
            if (!zero_alias_rad.empty())
            {
                ConfigParser::ParseAttribute2d(zero_bias_rad_, zero_alias_rad);
            }
            else
            {
                zero_bias_rad_ = 0;
            }

            monitor_header_.name = name_;
            monitor_header_.type = type_name_;
        }
        // virtual ~Device() {UnregisterAllNotifier();}
        virtual ~Device() {}

        unsigned int Id() const
        {
            return id_;
        }

        unsigned int SlaveId() const
        {
            return slave_id_;
        }

        unsigned long FullDeviceId() const
        {
            unsigned long fi = slave_id_;
            fi <<= 32;
            return fi | id_;
        }

        unsigned int ModelId() const
        {
            return model_id_;
        }

        std::string Name() const
        {
            return name_;
        }

        uint32_t BasicType() const
        {
            return basic_type_;
        }

        uint32_t Type() const
        {
            return type_;
        }

        std::string TypeName() const
        {
            return type_name_;
        }

        const DeviceMonitorHeader &MonitorHeader() const
        {
            return monitor_header_;
        }

        const std::vector<Number> &MonitorData() const
        {
            return monitor_data_;
        }

        virtual void UpdateRuntimeData() = 0;
        virtual void UpdateRuntimeDataTo(RobotData &data, const unsigned int slotIndex) = 0;

        // /**
        //  * @brief 总线输入设备的数据
        //  *
        //  * @param bus_data
        //  */
        // virtual void Input(void* bus_data) = 0;

        // /**
        //  * @brief 输出到总线的数据
        //  *
        //  * @return void*
        //  */
        // virtual void* Output() = 0;

        // public:
        // void RegisterNotifier(const ::kernel::OnNotifier *notifier)
        // {
        //   if (std::find_if(on_notifiers_.begin(), on_notifiers_.end(), [notifier](const ::kernel::OnNotifier *i){return notifier == i;}) == on_notifiers_.end())
        //   {
        //     on_notifiers_.emplace_back(notifier);
        //   }
        // }

        // void UnregisterNotifier(const ::kernel::OnNotifier *notifier)
        // {
        //   auto j = std::find_if(on_notifiers_.begin(), on_notifiers_.end(), [notifier](const ::kernel::OnNotifier *i){return notifier == i;});
        //   if (j != on_notifiers_.end())
        //   {
        //     on_notifiers_.erase(j);
        //   }
        // }

        // void UnregisterAllNotifier()
        // {
        //   on_notifiers_.clear();
        // }

        bool Enabled() const
        {
            return GET_DF_ENABLED(flags_);
        }

        uint32_t Flags() const
        {
            return flags_;
        }

        uint32_t Duties() const
        {
            return duties_;
        }

    protected:
        uint32_t basic_type_ = 0;
        uint32_t type_ = 0;
        unsigned int id_ = 0;
        unsigned int slave_id_ = 0;
        unsigned int model_id_ = 0;
        unsigned int flags_ = 0;
        unsigned int duties_ = 0;
        double zero_bias_rad_ = 0;
        std::string name_;
        std::string type_name_;

        DeviceMonitorHeader monitor_header_;
        std::vector<Number> monitor_data_;
        // std::vector<const ::kernel::OnNotifier *> on_notifiers_;

        SpdLoggerSharedPtr logger_;
    };

}

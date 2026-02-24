#pragma once

#include "bitbot_kernel/device/device.hpp"
#include "bitbot_kernel/device/device_factory.hpp"
#include "cfg/cfgparser.h"

#include "bitbot_kernel/device/device_mgr.hpp"

#include "cfg/cfgparser.h"
#include "cfg/cfgmgr.h"

#include <pugixml.hpp>

#include <vector>
#include <map>
#include <optional>
#include <algorithm>

namespace bitbot
{

    struct BusMonitorHeader
    {
        std::vector<DeviceMonitorHeader> devices;

        struct glaze
        {
            using T = BusMonitorHeader;
            static constexpr auto value = glz::object(
                "devices", &T::devices);
        };
    };

    template <typename DerivedT, typename DeviceT>
    class BusManagerTpl
    {

    public:
        BusManagerTpl()
            : logger_(Logger().ConsoleLogger())
        {
            bus_monitor_data_.reserve(1024);

            RegisterDevices();
        }

        ~BusManagerTpl()
        {
        }

        void ReadBus()
        {
            derived().ReadBus();
        }

        void WriteBus()
        {
            derived().WriteBus();
        }

        void RegisterDevices()
        {
            derived().RegisterDevices();
        }

        bool Configure(const std::string &config_file)
        {
            if (!cfg::ConfigManager::Instance().ParseConfigFile(config_file))
            {
                return false;
            }

            const auto &joint_params = cfg::ConfigManager::Instance().GetJointParams();
            CreateDevices(joint_params);
            const auto &imu_params = cfg::ConfigManager::Instance().GetImuParams();
            CreateDevices(imu_params);

            GenerateHeaders();

            return true;
        }

        void Configure(const pugi::xml_node &bus_node)
        {
            CreateDevices(bus_node);

            GenerateHeaders();
        }

        void GenerateHeaders()
        {
            devices_csv_headers_.clear();

            // std::vector<std::string> csv_headers;
            // for (auto &device : devices_)
            // {
            //     for (auto &header : device->MonitorHeader().headers)
            //     {
            //         csv_headers.push_back(device->MonitorHeader().name + "_" + header);
            //     }
            //     bus_monitor_header_.devices.push_back(device->MonitorHeader());
            // }
            // devices_csv_headers_.insert(devices_csv_headers_.end(), csv_headers.begin(), csv_headers.end());
        }

        const BusMonitorHeader &MonitorHeader()
        {
            return bus_monitor_header_;
        }

        const std::vector<Number> &MonitorData()
        {
            return bus_monitor_data_;
        }

        const std::vector<std::string> &DevicesCSVHeaders()
        {
            return devices_csv_headers_;
        }

        void UpdateRuntimeData()
        {
            bus_monitor_data_.clear();

            for (auto &device : devices_)
            {
                device->UpdateRuntimeData();
                bus_monitor_data_.insert(bus_monitor_data_.end(), device->MonitorData().begin(), device->MonitorData().end());
            }
        }

        template <typename T>
        void CreateDevices(const T &params)
        {
            std::vector<DeviceT *> devices;
            for (auto &param : params)
            {
                if (!param.is_enabled())
                {
                    continue;
                }
                DeviceT *device = DeviceFactory<DeviceT>::Instance().CreateDevice(param.dev_type, param);
                devices.push_back(device);
                DeviceManager::Instance().RegisterDevice(device);
            }

            if (devices_.empty())
            {
                devices_.swap(devices);
            }
            else
            {
                devices_.insert(devices_.end(), devices.begin(), devices.end());
            }
        }

        void CreateDevices(const pugi::xml_node &bus_node)
        {
            pugi::xml_node device_node = bus_node.child("device");
            if (bus_node.child("device").type() == pugi::node_null)
            {
                logger_->error("no device");

                return;
            }

            std::string device_type_str;
            while (device_node != NULL)
            {
                ConfigParser::ParseAttribute2s(device_type_str, device_node.attribute("type"));
                DeviceT *device = DeviceFactory<DeviceT>::Instance().CreateDevice(device_type_str, device_node);
                logger_->info("find device: id: {} name: {}", device->Id(), device->Name());
                devices_.push_back(device);

                device_node = device_node.next_sibling("device");
            }

            devices_num_ = devices_.size();

            for (auto &device : devices_)
            {
                id_device_map_[device->Id()] = device;
                DeviceManager::Instance().RegisterDevice(device);
            }
        }

        template <typename T>
        std::optional<T *> GetDevice(unsigned int id) const
        {
            auto device_i = id_device_map_.find(id);
            if (device_i == id_device_map_.end())
            {
                logger_->error("Failed to get device. id {} is out of range.", id);
                return std::nullopt;
            }
            else
            {
                auto device = dynamic_cast<T *>(device_i->second);
                if (device == nullptr)
                {
                    logger_->error("Failed to get device {}. Error device type. Actual device type is {}.", id, device_i->second->Type());
                    return std::nullopt;
                }
                else
                {
                    std::optional<T *> val(device);
                    return val;
                }
            }
        }

    public:
        const std::vector<DeviceT *> *GetAllDevices() const
        {
            return &devices_;
        }

        std::vector<DeviceT *> *GetAllDevices()
        {
            return &devices_;
        }

    protected:
        std::vector<DeviceT *> devices_;
        std::map<unsigned int, DeviceT *> id_device_map_;

        size_t devices_num_ = 0;

        BusMonitorHeader bus_monitor_header_;
        std::vector<Number> bus_monitor_data_;
        std::vector<std::string> devices_csv_headers_;

        SpdLoggerSharedPtr logger_;

    private:
        DerivedT &derived()
        {
            return static_cast<DerivedT &>(*this);
        }

        struct accessor : DerivedT
        {
            // static void aRegisterDevices(DerivedT& derived)
            // {
            //   void (DerivedT::*fn_register)() = &accessor::RegisterDevices;
            //   return (derived.*fn_register)();
            // }
        };
    };

}

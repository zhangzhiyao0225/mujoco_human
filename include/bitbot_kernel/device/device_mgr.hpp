#pragma once

#ifndef DEVICE_INST_H_INCLUDE
#define DEVICE_INST_H_INCLUDE

#include "bitbot_kernel/device/device.hpp"

#include <string>
#include <map>
#include <vector>

// namespace kernel
// {
//     struct OnNotifier;
// }

namespace bitbot
{
    typedef std::vector<Device *> device_vector_t;

    class DeviceManager
    {
    private:
        DeviceManager() = default;
        ~DeviceManager() = default;

        DeviceManager(const DeviceManager &) = delete;
        DeviceManager(DeviceManager &&) = delete;
        DeviceManager &operator=(const DeviceManager &) = delete;
        DeviceManager &operator=(DeviceManager &&) = delete;

    protected:
        union device_id_union
        {
            device_id_union(const device_id_union &others)
                : full_id_(others.full_id_)
            {
            }

            device_id_union(const long full_id)
                : full_id_(full_id)
            {
            }

            device_id_union(const int can_id, const int ether_id)
            {
                can_ethercat_.can_id_ = can_id;
                can_ethercat_.ether_id_ = ether_id;
            }

            unsigned long full_id_;
            struct can_ethercat_pair
            {
                unsigned int can_id_;
                unsigned int ether_id_;
            } can_ethercat_;

            bool operator<(const device_id_union &others) const
            {
                return full_id_ < others.full_id_;
            }
        };

        struct DeviceIdCompare
        {
            bool operator()(const device_id_union &lhs, const device_id_union &rhs) const
            {
                return lhs < rhs;
            }
        };

    public:
        typedef std::map<device_id_union, Device *, DeviceIdCompare> can_and_ether_2_device_map_t;
        typedef std::unordered_map<unsigned int, Device *> can_and_ether_2_device_hash_t_;
        typedef std::array<device_vector_t, 8> device_vector_array_t;

    public:
        static DeviceManager &Instance()
        {
            static DeviceManager dm;
            return dm;
        }

    public:
        void RegisterDevice(Device *device)
        {
            can_and_ether_2_device_map_[device_id_union(device->FullDeviceId())] = device;
            model_id_2_device_map_[device->ModelId()] = device;

            if (GET_DD_EC_ENABLED(device->Duties()))
            {
                duty_2_device_array_[DD_POS_EC].push_back(device);
            }

            if (GET_DD_USB_ENABLED(device->Duties()))
            {
                duty_2_device_array_[DD_POS_USB].push_back(device);
            }
        }

        can_and_ether_2_device_map_t &ModelId2DeviceMap()
        {
            return can_and_ether_2_device_map_;
        }

        device_vector_t *GetDevicesByDuty(unsigned int duty)
        {
            return &duty_2_device_array_[duty];
        }

        template <typename T>
        T *GetDeviceByModelId(unsigned int modelId)
        {
            return static_cast<T *>(model_id_2_device_map_[modelId]);
        }

    protected:
        can_and_ether_2_device_map_t can_and_ether_2_device_map_;
        can_and_ether_2_device_hash_t_ model_id_2_device_map_;
        device_vector_array_t duty_2_device_array_;
    };

}

#endif // DEVICE_INST_H_INCLUDE

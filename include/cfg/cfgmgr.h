#pragma once
#ifndef BITBOT_CFG_MGR_H
#define BITBOT_CFG_MGR_H

#include <string>
#include <vector>
#include "declarations/declarations.hpp"

namespace pugi
{
    class xml_node;
} // namespace pugi

namespace bitbot
{
    class ConfigParser;

    namespace cfg
    {
        struct ConfigLogParam
        {
            std::string path_name;
            std::string log_file_name;
            std::string level;
            std::string log_data_name;
        };

        struct ConfigWebSocketParam
        {
            int port;
            std::string settings_file;
        };

        struct ConfigSubscriberParam
        {
            int32_t domain_id;

            std::string participant_name;
            std::string topic_name;
            std::string type_name;
            bool enabled{true};
            bool simulated{false};
        };

        struct ConfigPublisherParam
        {
            int domain_id;

            std::string participant_name;
            std::string topic_name;
            std::string type_name;
            bool enabled{true};
            bool simulated{false};
        };

        struct ConfigDdsParam
        {
            ConfigSubscriberParam sp;
            ConfigPublisherParam pp;
        };

        struct ConfigEthercatParam
        {
            std::string nc_name;
        };

        struct ConfigDevicesParam
        {
            u_int32_t flags{0};
            u_int32_t effectived_num;
        };

        struct ConfigDeviceBaseParam
        {
            int32_t dev_id{-1};
            int32_t model_id{-1};
            std::string dev_type;
            std::string dev_name;

            double zero_bias{0.0};

            u_int32_t flags{0};

            bool is_enabled() const
            {
                return GET_DF_ENABLED(flags);
            }
        };

        struct ConfigJointParam : public ConfigDeviceBaseParam
        {
            std::string mode;
            int32_t direction;

            int32_t slave_id;

            float kp;
            declarations::RangePair<decltype(kp)> kpp;

            float kd;
            declarations::RangePair<decltype(kd)> kdp;

            declarations::RangePair<float> velp;
            declarations::RangePair<float> posp;
            declarations::RangePair<float> torp;
            declarations::RangePair<float> curp;

            declarations::RangePair<float> mtp;
            declarations::RangePair<float> dtp;

            float tor_const;
        };

        struct ConfigImuParam : public ConfigDeviceBaseParam
        {
            std::string dev;
        };

        typedef std::vector<ConfigDdsParam> ddses_param_t;
        typedef std::vector<ConfigEthercatParam> ethercats_param_t;
        typedef std::vector<ConfigJointParam> joints_param_t;
        typedef std::vector<ConfigImuParam> imus_param_t;

        struct ConfigJointInfoParam : public ConfigDevicesParam
        {
            joints_param_t joints;
        };

        struct ConfigImuInfoParam : public ConfigDevicesParam
        {
            imus_param_t imus;
        };

        class ConfigManager
        {
        private:
            ConfigManager() = default;
            ~ConfigManager() = default;

            ConfigManager(const ConfigManager &) = delete;
            ConfigManager(ConfigManager &&) = delete;
            ConfigManager &operator=(const ConfigManager &) = delete;
            ConfigManager &operator=(ConfigManager &&) = delete;

        public:
            unsigned int GetAppType() const { return app_type_; }
            void SetAppType(unsigned int app)
            {
                if (app_type_ != app)
                {
                    app_type_ = app;
                }
            }

        public:
            bool ParseConfigFile(const std::string &cfgFile);
            bool ParseConfigData(const std::string &cfgData);

        public:
            // Getter functions for configuration parameters
            const std::string &GetConfFile() const { return conf_file_; }
            const ConfigLogParam &GetLogParam() const { return log_param_; }
            const ConfigWebSocketParam &GetWebSocketParam() const { return websocket_param_; }
            const ddses_param_t &GetDdsParams() const { return ddses_param_; }
            const ethercats_param_t &GetEthercatParams() const { return ethercats_param_; }
            const joints_param_t &GetJointParams() const { return joints_param_.joints; }
            const imus_param_t &GetImuParams() const { return imus_param_.imus; }

            // Optional: Individual access to vector elements
            const ConfigDdsParam &GetDdsParam(size_t index) const
            {
                return ddses_param_.at(index);
            }

            const ConfigEthercatParam &GetEthercatParam(size_t index) const
            {
                return ethercats_param_.at(index);
            }

            const ConfigJointParam &GetJointParam(size_t index) const
            {
                return joints_param_.joints.at(index);
            }

            const ConfigImuParam &GetImuParam(size_t index) const
            {
                return imus_param_.imus.at(index);
            }

            // Optional: Get vector sizes
            size_t GetDdsParamCount() const { return ddses_param_.size(); }
            size_t GetEthercatParamCount() const { return ethercats_param_.size(); }
            size_t GetJointParamCount() const { return joints_param_.joints.size(); }
            size_t GetImuParamCount() const { return imus_param_.imus.size(); }

            size_t GetEffectiveJointCount() const
            {
                u_int32_t sz = (u_int32_t)joints_param_.joints.size();
                return sz <= joints_param_.effectived_num ? sz : joints_param_.effectived_num;
            }

            size_t GetEffectiveImuCount() const
            {
                u_int32_t sz = (u_int32_t)imus_param_.imus.size();
                return sz <= imus_param_.effectived_num ? sz : imus_param_.effectived_num;
            }

            u_int32_t Frequency() const
            {
                return freq_;
            }

        public:
            static ConfigManager &Instance()
            {
                static ConfigManager instance;
                return instance;
            }

        private:
            bool Parse(const ConfigParser &parser);

            bool ParseLogger(const pugi::xml_node &node);
            bool ParseBackend(const pugi::xml_node &node);
            bool ParseCommunication(const pugi::xml_node &node);
            bool ParseSelectedCommunication(const pugi::xml_node &node, const std::string &node_name);
            bool ParseDds(const pugi::xml_node &node);
            bool ParseDdsSubscriber(const pugi::xml_node &node, ConfigSubscriberParam &sp);
            bool ParseDdsPublisher(const pugi::xml_node &node, ConfigPublisherParam &pp);
            bool ParseWebsocket(const pugi::xml_node &node);
            bool ParseEthercat(const pugi::xml_node &node);
            bool ParseBus(const pugi::xml_node &node);
            bool ParseDeviceParentParam(const pugi::xml_node &node, ConfigDevicesParam &dp, u_int32_t def_length);
            bool ParseDeviceBase(const pugi::xml_node &node, ConfigDeviceBaseParam &bp);
            bool ParseJoints(const pugi::xml_node &node);
            bool ParseJoint(const pugi::xml_node &node, ConfigJointParam &ip);
            bool ParseImus(const pugi::xml_node &node);
            bool ParseImu(const pugi::xml_node &node, ConfigImuParam &ip);

        private:
            // #define TOOL_TOOL 1 // motor control cmd
            // #define TOOL_TOOL 2 // motor reset/ set / query
            // #define TOOL_TOOL 0 // test
            unsigned int app_type_ = 0;
            std::string conf_file_;
            ConfigLogParam log_param_;
            ConfigWebSocketParam websocket_param_;
            ddses_param_t ddses_param_;
            ethercats_param_t ethercats_param_;
            ConfigJointInfoParam joints_param_;
            ConfigImuInfoParam imus_param_;
            u_int32_t freq_{500};
        };
    } // namespace cfg
}

#endif // BITBOT_CFG_MGR_H

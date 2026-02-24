#ifndef EC_PROCESSOR_H
#define EC_PROCESSOR_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>

struct EtherCAT_Msg;

namespace bitbot
{
    class Device;
    class EtherCanDevice;

    namespace cfg
    {
        struct ConfigEthercatParam;

    } // namespace cfg

    namespace ec
    {
        class Processor
        {
        private:
            Processor() = default;
            ~Processor() = default;

            Processor(const Processor &) = delete;
            Processor(Processor &&) = delete;

            Processor &operator=(const Processor &) = delete;
            Processor &operator=(Processor &&) = delete;

        public:
            static Processor &Instance()
            {
                static Processor instance;
                return instance;
            }

        public:
            int Init(const cfg::ConfigEthercatParam &param, const std::vector<Device *> &devices);

        public:
            void WriteBus();
            void ReadBus();

        protected:
            int InitEnv(const std::string &ifname);
            int InitDevices(const std::vector<Device *> &devices);

        private:
            // bitbot bus variables
            std::vector<std::vector<EtherCanDevice *>> CAN_Device_By_EtherCAT_ID; // for device write
            std::map<size_t, std::vector<EtherCanDevice *>> CAN_Device_By_CAN_ID; // for device read

            std::vector<EtherCAT_Msg *> CAN_BusReadBuffer;
            std::vector<EtherCAT_Msg *> CAN_BusWriteBuffer;

        private:
            // soem related vairables
            bool needlf;
            bool inOP;
            uint64_t num;
            int expectedWKC;
            int8_t IOmap[4096];
            int wkc;
            int err_count = 0;
            int err_iteration_count = 0;

            static constexpr int K_ETHERCAT_ERR_PERIOD = 100;
            static constexpr int K_ETHERCAT_ERR_MAX = 20;
            static constexpr int EC_TIMEOUTMON = 500;
            static constexpr size_t currentgroup = 0;

            void EtherCATStateCheck();
            static constexpr size_t check_cycle = 100;
            size_t check_cnt = 1;
        }; // class Processor

    } // namespace ec
} // namespace bitbot

#endif // EC_PROCESSOR_H

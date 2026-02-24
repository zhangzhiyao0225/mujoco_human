#ifndef IMU_PROCESSOR_H
#define IMU_PROCESSOR_H

#include <string>
#include <vector>
#include <map>

namespace bitbot
{
    class Device;
    class ImuDevice;

    namespace cfg
    {
        struct ConfigEthercatParam;

    } // namespace cfg

    namespace imu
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
            int Init(const std::vector<Device *> &devices);

        public:
            void ReadBus();

        private:
            std::vector<ImuDevice *> devices_;
        }; // class Processor

    } // namespace imu
} // namespace bitbot

#endif // IMU_PROCESSOR_H

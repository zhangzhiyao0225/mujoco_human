#ifndef DEV_NOTIFIER_INST_H
#define DEV_NOTIFIER_INST_H

namespace kernel
{
    struct OnNotifier;
} // namespace kernel

namespace bitbot
{
    class Device;

    namespace ui
    {
        class DeviceNotifier
        {
        private:
            DeviceNotifier(/* args */);
            DeviceNotifier(const DeviceNotifier &) = delete;
            DeviceNotifier(DeviceNotifier &&) = delete;
            DeviceNotifier &operator=(const DeviceNotifier &) = delete;
            DeviceNotifier &operator=(DeviceNotifier &&) = delete;
            public:
            ~DeviceNotifier();
            
            public:
            static DeviceNotifier &Instance()
            {
                static DeviceNotifier _;
                return _;
            }

            public:
            const struct ::kernel::OnNotifier *GetNotifier() const;
            void SetNotifier(const struct ::kernel::OnNotifier *notifier);

            private:
            static void OnActionDone(const ::bitbot::Device *source, int result, unsigned int action, void *userData);
            static void OnAlarm(const ::bitbot::Device *source, unsigned int alarm, void *alarmInfo);
            static void OnError(const ::bitbot::Device *source, unsigned int error, void *errorInfo);
            private:
            const struct ::kernel::OnNotifier *on_notifier_;
        };
} // namespace ui
    
} // namespace bitbot


#endif // DEV_NOTIFIER_INST_H

#ifndef TYPE_DECL_H
#define TYPE_DECL_H

namespace bitbot
{
    class Device;
} // namespace bitbot


enum ResCodeEnumType : int
{
    RC_Uninitial = -2,
    RC_Error = -1,
    RC_Ok,
    RC_OkNoSend,
    RC_WaitMoreTime,
};


namespace kernel
{
    constexpr float tol5 = 1E-5F;
    constexpr float tol4 = 1E-4F;
    constexpr float tol3 = 1E-3F;
    constexpr float tol2 = 1E-2F;
    constexpr float tol1 = 1E-1F;

    enum class TriggerEnumType : unsigned short
    {
        TG_Never = 0,
        TG_Once,
        TG_ChangedOnly,
        TG_Always,
    };

    struct OnNotifier
    {
        /**
         * @brief called when action is done
         * @param source [i] Device, the device cared
         * @param result [i] int, 0 means ok, <0 means error code, >0 means customized
         * @param action [i] unsigned int, action type
         * @param userData [i] user data
         */
        typedef void (*OnActionDoneFn)(const ::bitbot::Device *source, int result, unsigned int action, void *userData);
        OnActionDoneFn pfnOnActionDone;
        /**
         * @brief call when alarm occured
         * @param source [i] Device, the device cared
         * @param alarm [i] unsigned int, alarm type
         * @param alarmInfo [i] user data for alarm info
         */
        typedef void (*OnAlarmFn)(const ::bitbot::Device *source, unsigned int alarm, void *alarmInfo);
        OnAlarmFn pfnOnAlarm;
        /**
         * @brief call when error occured
         * @param source [i] Device, the device cared
         * @param error [i] unsigned int, error type
         * @param errorInfo [i] user data for error info
         */
        typedef void (*OnErrorFn)(const ::bitbot::Device *source, unsigned int error, void *errorInfo);
        OnErrorFn pfnOnError;

        /**
         * used for OnAlarmFn
         */
        TriggerEnumType alarmTriggeType;

        /**
         * used for OnErrorFn
         */
        TriggerEnumType errorTriggeType;
    };

} // namespace kernel


#endif // TYPE_DECL_H

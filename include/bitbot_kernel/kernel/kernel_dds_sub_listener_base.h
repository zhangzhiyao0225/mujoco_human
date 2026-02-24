#ifndef KERNEL_DDS_SUB_LISTENER_BASE_H
#define KERNEL_DDS_SUB_LISTENER_BASE_H

#include "ddsforward.h"
#include "if_read_worker.h"

#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/DataReaderListener.hpp>

namespace bitbot
{
    class IReadWorker;

    class BackSubListener : public ::eprosima::fastdds::dds::DataReaderListener
    {
    public:
        BackSubListener(std::shared_ptr<IReadWorker> reader);
        // BackSubListener(IReadWorker *reader);

        ~BackSubListener() override;
        
        void on_subscription_matched(
                ::eprosima::fastdds::dds::DataReader*,
                const ::eprosima::fastdds::dds::SubscriptionMatchedStatus& info) override;

        void on_data_available(::eprosima::fastdds::dds::DataReader* reader) override;

        /**
         * Virtual method to be called when a topic misses the deadline period
         *
         * @param reader DataReader
         * @param status The requested deadline missed status
         */
        RTPS_DllAPI virtual void on_requested_deadline_missed(
                ::eprosima::fastdds::dds::DataReader* reader,
                const ::eprosima::fastrtps::RequestedDeadlineMissedStatus& status);

        /**
         * @brief Method called when the liveliness status associated to a subscriber changes
         *
         * @param reader The DataReader
         * @param status The liveliness changed status
         */
        RTPS_DllAPI virtual void on_liveliness_changed(
                ::eprosima::fastdds::dds::DataReader* reader,
                const ::eprosima::fastrtps::LivelinessChangedStatus& status);

        /**
         * @brief Method called when a sample was rejected.
         *
         * @param reader The DataReader
         * @param status The rejected status
         */
        RTPS_DllAPI virtual void on_sample_rejected(
                ::eprosima::fastdds::dds::DataReader* reader,
                const ::eprosima::fastrtps::SampleRejectedStatus& status);

        /**
         * @brief Method called an incompatible QoS was requested.
         *
         * @param reader The DataReader
         * @param status The requested incompatible QoS status
         */
        RTPS_DllAPI virtual void on_requested_incompatible_qos(
                ::eprosima::fastdds::dds::DataReader* reader,
                const ::eprosima::fastdds::dds::RequestedIncompatibleQosStatus& status);

        /**
         * @brief Method called when a sample was lost.
         *
         * @param reader The DataReader
         * @param status The sample lost status
         */
        RTPS_DllAPI virtual void on_sample_lost(
                ::eprosima::fastdds::dds::DataReader* reader,
                const ::eprosima::fastdds::dds::SampleLostStatus& status);

        std::atomic_int samples_;
        std::shared_ptr<IReadWorker> reader_;
        // IReadWorker *reader_{};
    };

}

#endif // KERNEL_DDS_SUB_LISTENER_BASE_H

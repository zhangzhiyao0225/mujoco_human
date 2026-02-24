#ifndef KERNEL_DDS_SUB_BASE_H
#define KERNEL_DDS_SUB_BASE_H

#include "kernel_dds_param.h"
#include <memory>

#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>

#include "declarations/types.h"

#include <readerwriterqueue/readerwriterqueue.h>
#include <readerwriterqueue/readerwritercircularbuffer.h>

namespace bitbot
{
    class IReadWorker;
    class BackSubListener;
    struct BackSubQosParam
    {
        const ::eprosima::fastdds::dds::SubscriberQos *sq = &::eprosima::fastdds::dds::SUBSCRIBER_QOS_DEFAULT;
        const ::eprosima::fastdds::dds::DataReaderQos *rq = &::eprosima::fastdds::dds::DATAREADER_QOS_DEFAULT;
    };

    struct BackSubscriberInitParam : public BackDdsPlayerInitParam
    {
        BackSubQosParam subQos;
    };

    using SubQueue_t = moodycamel::ReaderWriterQueue<std::vector<std::pair<EventId, EventValue>>>;

    class BackSubscriber : public BackDdsPlayer
    {
    public:
        BackSubscriber(::eprosima::fastdds::dds::DomainId_t domainId, ::eprosima::fastdds::dds::TopicDataType *topicDataType, std::shared_ptr<IReadWorker> reader, std::shared_ptr<BackSubListener> listener = nullptr);
        // BackSubscriber(::eprosima::fastdds::dds::DomainId_t domainId, ::eprosima::fastdds::dds::TopicDataType *topicDataType, IReadWorker *reader, BackSubListener *listener = nullptr);
        virtual ~BackSubscriber();

    public:
        SubQueue_t &GetActionsQueue() { return actions_sub_queue_; };
        const SubQueue_t &GetActionsQueue() const { return actions_sub_queue_; };

    public:
        ResCodeEnumType ProcEvent(void *userData);

    protected:
        virtual int InitDirector(const BackDdsPlayerInitParam &param);
        virtual int InitClerks(const BackDdsPlayerInitParam &param);

    public:
        virtual void Uninit();

    protected:
        virtual void Run();

    protected:
        SubQueue_t actions_sub_queue_;
        ::eprosima::fastdds::dds::Subscriber *subscriber_{};
        ::eprosima::fastdds::dds::DataReader *reader_{};
        std::shared_ptr<BackSubListener> listener_;
        std::shared_ptr<IReadWorker> worker_;
        // BackSubListener *listener_{};
        // IReadWorker *worker_{};
    };
}

#endif // KERNEL_DDS_SUB_BASE_H

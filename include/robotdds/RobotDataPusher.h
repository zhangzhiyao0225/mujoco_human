#pragma once

#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/topic/Topic.hpp>
#include <fastdds/dds/core/status/StatusMask.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <thread>
#include <atomic>
#include <condition_variable>
#include "RobotDataPubSubTypes.h"
#include "readerwritercircularbuffer.h"

//extern moodycamel::BlockingReaderWriterCircularBuffer<RobotData> g_user_data_queue;

class RobotDataPusher
{
public:
    RobotDataPusher(int domain_id = 0, const std::string& topic_name = "RobotDataTopic");
    ~RobotDataPusher();

    void start();
    void stop();
    bool is_running() const { return running_; }

private:
    void run();
    void reconnect();

    std::string topic_name_;
    int domain_id_;

    // FastDDS
    eprosima::fastdds::dds::DomainParticipant* participant_{nullptr};
    eprosima::fastdds::dds::Publisher* publisher_{nullptr};
    eprosima::fastdds::dds::DataWriter* writer_{nullptr};
    eprosima::fastdds::dds::Topic* topic_{nullptr};
    eprosima::fastdds::dds::TypeSupport type_;

    std::thread thread_;
    std::atomic<bool> running_{false};
    std::condition_variable cv_;
    std::mutex mtx_;
};

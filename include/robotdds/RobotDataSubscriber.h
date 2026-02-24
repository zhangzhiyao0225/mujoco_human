#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include "RobotDataPubSubTypes.h"
#include <fastdds/dds/subscriber/DataReaderListener.hpp>
#include "RobotDataPubSubTypes.h"
#include <fastdds/dds/topic/Topic.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>
using namespace eprosima::fastdds::dds;

class RobotDataListener : public DataReaderListener
{
public:
    void on_data_available(DataReader *reader) override
    {
        RobotData data;
        SampleInfo info;
        if (reader->take_next_sample(&data, &info) == ReturnCode_t::RETCODE_OK)
        {
            if (info.instance_state == ALIVE_INSTANCE_STATE)
            {
                // 收到新数据
                printf("收到RobotData: timestamp=%ld, voltage=%.2f, emergency=%d\n",
                   data.timestamp(), data.battery_voltage(), data.emergency_stop());
            }
        }
    }
};

class RobotDataSubscriber
{
public:
    RobotDataSubscriber(int domain_id, const std::string &topic_name)
        : domain_id_(domain_id), topic_name_(topic_name)
    {
        listener_ = new RobotDataListener();
    }

    ~RobotDataSubscriber()
    {
        stop();
        if (reader_)
            subscriber_->delete_datareader(reader_);
        if (topic_)
            participant_->delete_topic(topic_);
        if (subscriber_)
            participant_->delete_subscriber(subscriber_);
        if (participant_)
            DomainParticipantFactory::get_instance()->delete_participant(participant_);
        delete listener_;
    }

    void start()
    {
        // 1. 先创建 participant_
        DomainParticipantQos pqos = PARTICIPANT_QOS_DEFAULT;
        participant_ = DomainParticipantFactory::get_instance()->create_participant(domain_id_, pqos);
        if (!participant_)
        {
            std::cerr << "[FATAL] participant 创建失败！" << std::endl;
            return;
        }

        // 2. 注册 type_
        type_.reset(new RobotDataPubSubType());
        participant_->register_type(type_);

        // 3. 创建 subscriber_
        subscriber_ = participant_->create_subscriber(SUBSCRIBER_QOS_DEFAULT);
        if (!subscriber_)
        {
            std::cerr << "[FATAL] subscriber 创建失败！" << std::endl;
            return;
        }

        // 4. 创建 topic_
        topic_ = participant_->create_topic(topic_name_, type_->getName(), TOPIC_QOS_DEFAULT);
        if (!topic_)
        {
            std::cerr << "[FATAL] topic 创建失败！类型名 = " << type_->getName() << std::endl;
            return;
        }

        // 5. 创建 reader_
        DataReaderQos rqos = DATAREADER_QOS_DEFAULT;
        rqos.reliability().kind = ReliabilityQosPolicyKind::BEST_EFFORT_RELIABILITY_QOS;
        rqos.history().kind = HistoryQosPolicyKind::KEEP_LAST_HISTORY_QOS;
        rqos.history().depth = 10;

        reader_ = subscriber_->create_datareader(topic_, rqos, listener_);
        if (!reader_)
        {
            std::cerr << "[FATAL] datareader 创建失败！" << std::endl;
            return;
        }
    }

    void stop()
    {
        // 按需实现 stop 逻辑
    }

private:
    int domain_id_;
    std::string topic_name_;
    TypeSupport type_;
    DomainParticipant *participant_{nullptr};
    Subscriber *subscriber_{nullptr};
    Topic *topic_{nullptr};
    DataReader *reader_{nullptr};
    RobotDataListener *listener_{nullptr};
};

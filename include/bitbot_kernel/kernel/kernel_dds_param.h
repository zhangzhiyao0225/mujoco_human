#ifndef KERNEL_DDS_PARAM_H
#define KERNEL_DDS_PARAM_H

#include "ddsforward.h"

#include "bitbot_kernel/kernel/typedecl.h"
 
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipant.hpp>

namespace eprosima
{
  namespace fastdds
  {
    namespace dds
    {
      class TopicDataType;
    }
  }
}

namespace bitbot
{
    class IReadWorker;
    class IWriteWorker;

    class BackPubListener;
    class BackSubListener;

    struct BackDdsPlayerInitParam
    {
        std::string participantName;
        std::string topicName;
        std::string typeName;
        ::eprosima::fastdds::dds::TopicDataType *topicDataType{};
        const ::eprosima::fastdds::dds::DomainParticipantQos *participantQos = &::eprosima::fastdds::dds::PARTICIPANT_QOS_DEFAULT;
        const ::eprosima::fastdds::dds::TopicQos *topicQos = &::eprosima::fastdds::dds::TOPIC_QOS_DEFAULT;
    };

  class BackDdsPlayer
  {
    public:

    constexpr static const unsigned char kIdle = 0x0;
    constexpr static const unsigned char kRunning = 0x1;
    constexpr static const unsigned char kMask = 0xFF;

    public:
    BackDdsPlayer(::eprosima::fastdds::dds::DomainId_t domainId, ::eprosima::fastdds::dds::TopicDataType *topicDataType);
    virtual ~BackDdsPlayer();

  public:
        int InitParam(const void *param);
    protected:
    virtual int PreInit(const BackDdsPlayerInitParam &param);
    virtual int InitParticipant(const BackDdsPlayerInitParam &param);
    virtual int InitSupportedTypes(const BackDdsPlayerInitParam &param);
    virtual int InitTopic(const BackDdsPlayerInitParam &param);
    virtual int InitDirector(const BackDdsPlayerInitParam &param);
    virtual int InitClerks(const BackDdsPlayerInitParam &param);
    virtual int PostInit(const BackDdsPlayerInitParam &param);
    public:
    virtual void Uninit();

    public:
    int Startup();
    int Stop();
    inline bool IsRunning() const { return run_mask_ & kRunning; };

    protected:
    virtual void Run() = 0;

    protected:
    ::eprosima::fastdds::dds::DomainId_t domainId_{};
    ::eprosima::fastdds::dds::DomainParticipant* participant_{};
    ::eprosima::fastdds::dds::Topic* topic_{};
    ::eprosima::fastdds::dds::TypeSupport type_{};

    unsigned char run_mask_{kIdle};

    std::thread run_thread_;
    // DataReader* reader_{};
    // RobotData robot_data_;
  };

}

#endif // KERNEL_DDS_PARAM_H

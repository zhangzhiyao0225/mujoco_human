#ifndef KERNEL_DDS_PUB_BASE_H
#define KERNEL_DDS_PUB_BASE_H

#include "kernel_dds_param.h"
#include <memory>

#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>

#include "write_proxy.h"

namespace bitbot
{
  class IWriteWorker;
  class BackPubListener;
  struct BackPubQosParam
  {
    const ::eprosima::fastdds::dds::PublisherQos *pq = &::eprosima::fastdds::dds::PUBLISHER_QOS_DEFAULT;
    const ::eprosima::fastdds::dds::DataWriterQos *wq = &::eprosima::fastdds::dds::DATAWRITER_QOS_DEFAULT;
  };

  struct BackPublisherInitParam : public BackDdsPlayerInitParam
  {
    BackPubQosParam pubQos;
  };

  class BackPublisher : public BackDdsPlayer
  {
  public:
    // BackPublisher(::eprosima::fastdds::dds::DomainId_t domainId, ::eprosima::fastdds::dds::TopicDataType *topicDataType, IWriteWorker *worker, BackPubListener* listener = nullptr);
    BackPublisher(::eprosima::fastdds::dds::DomainId_t domainId, ::eprosima::fastdds::dds::TopicDataType *topicDataType, std::shared_ptr<IWriteWorker> worker, std::shared_ptr<BackPubListener> listener = nullptr);
    virtual ~BackPublisher();

  protected:
    virtual int InitDirector(const BackDdsPlayerInitParam &param);
    virtual int InitClerks(const BackDdsPlayerInitParam &param);

  public:
    virtual void Uninit();

  public:
    template <class O>
    void PushData(O cmd)
    {
      static PushDataAdaptor<O> w;
      w(worker_, std::forward<O>(cmd));
    }

  protected:
    void Run();

  protected:
    ::eprosima::fastdds::dds::Publisher *publisher_{};
    ::eprosima::fastdds::dds::DataWriter *writer_{};
    std::shared_ptr<BackPubListener> listener_;
    std::shared_ptr<IWriteWorker> worker_;
    // BackPubListener* listener_{};
    // IWriteWorker *worker_{};
  };
}

#endif // KERNEL_DDS_PUB_BASE_H

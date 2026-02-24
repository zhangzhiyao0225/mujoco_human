#ifndef IF_READ_WORKER_H
#define IF_READ_WORKER_H

#include "if_worker.h"
#include "ddsforward.h"

namespace bitbot
{
  class IReadWorker : public IWorker
  {
    public:
    virtual ~IReadWorker() = default;
    public:

    virtual int Read(::eprosima::fastdds::dds::DataReader *reader, unsigned int ms) = 0;

    virtual ResCodeEnumType Work(::eprosima::fastdds::dds::DataReader *reader, void *userData) = 0;
  };
}

#endif // IF_READ_WORKER_H

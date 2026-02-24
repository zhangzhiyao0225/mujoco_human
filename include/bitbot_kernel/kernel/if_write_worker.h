#ifndef IF_WRITE_WORKER_H
#define IF_WRITE_WORKER_H

#include "if_worker.h"
#include "ddsforward.h"

namespace bitbot
{
  class IWriteWorker : public IWorker
  {
    public:
    virtual ~IWriteWorker() = default;
    public:

    virtual int Write(::eprosima::fastdds::dds::DataWriter *writer, unsigned int ms) = 0;
  };
}

#endif // IF_WRITE_WORKER_H

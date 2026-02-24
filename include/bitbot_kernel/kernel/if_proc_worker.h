#ifndef IF_PROC_WORKER_H
#define IF_PROC_WORKER_H

#include "if_worker.h"
#include "ddsforward.h"

namespace bitbot
{
  class IProcWorker : public IWorker
  {
    public:
    virtual ~IProcWorker() = default;
    public:

    virtual int Proc(::eprosima::fastdds::dds::DataWriter *writer, unsigned int ms) = 0;
  };
}

#endif // IF_PROC_WORKER_H

#ifndef KERNEL_DDS_PUB_TPL_H
#define KERNEL_DDS_PUB_TPL_H

#include <readerwriterqueue/readerwriterqueue.h>
#include <readerwriterqueue/readerwritercircularbuffer.h>
#include "kernel_dds_pub_listener_base.h"
#include "if_write_worker.h"



namespace bitbot
{
  template<typename T, typename Q = moodycamel::BlockingReaderWriterCircularBuffer<T>>
  class WriteWorkerTpl : public IWriteWorker
    {
    public:

        WriteWorkerTpl(size_t cap)
            : matched_(0)
            , queue_(cap)
        {
        }

        ~WriteWorkerTpl() override
        {
        }

    public:
        virtual int Write(::eprosima::fastdds::dds::DataWriter* writer, unsigned int ms)
        {
            T d;
            if (queue_.wait_dequeue_timed(d, std::chrono::milliseconds(50)))
            {
                writer->write(&d);

                return 0;
            }

            return -1;
        }

        int PushData(T && data)
        {
            if (!queue_.try_enqueue(std::move(data)))
            {
                return -1;
            }
            return 0;
        }

        protected:
        std::atomic_int matched_;
        Q queue_;
    };

  }

#define INIT_PUB_PTR(OutPubPtr, MsgType, domainId, InitParamPtr, ListnerPtr)                  \
std::shared_ptr<bitbot::IWriteWorker> ww__workerptr = std::make_shared<bitbot::WriteWorkerTpl<MsgType>>(16);      \
OutPubPtr= std::make_shared<bitbot::BackPublisher>(domainId, new MsgType##PubSubType, ww__workerptr, ListnerPtr);                   \
OutPubPtr->InitParam(InitParamPtr)

#define SIMPLE_INIT_PUB_PTR(OutPubPtr, MsgType, domainId, InitParamPtr)                  \
INIT_PUB_PTR(OutPubPtr, MsgType, domainId, InitParamPtr, nullptr)

#endif // KERNEL_DDS_PUB_TPL_H

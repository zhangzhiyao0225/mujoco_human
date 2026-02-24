#ifndef KERNEL_DDS_SUB_TPL_H
#define KERNEL_DDS_SUB_TPL_H

#include "kernel_dds_sub_listener_base.h"
#include "if_read_worker.h"
#include "proc_proxy.h"

#include <readerwriterqueue/readerwriterqueue.h>
#include <readerwriterqueue/readerwritercircularbuffer.h>

namespace bitbot
{
    template<typename T, typename D, typename Q = moodycamel::BlockingReaderWriterCircularBuffer<T>, typename A = ProcDataAdaptor<D, T>>
    class ReadWorkerTpl : public IReadWorker
    {
        public:
        ReadWorkerTpl(std::size_t cap)
            : queue_(cap)
        {
        }

        ~ReadWorkerTpl() override
        {
        }

        public:
        virtual int Read(::eprosima::fastdds::dds::DataReader *reader, unsigned int ms) override
        {
            ::eprosima::fastdds::dds::SampleInfo info;
            T rc;
            ::eprosima::fastrtps::types::ReturnCode_t res = reader->take_next_sample(&rc, &info);
            if (res == ::eprosima::fastrtps::types::ReturnCode_t::RETCODE_OK)
            {
                if (info.valid_data)
                {
                    queue_.try_enqueue(std::move(rc));
                    return 1;
                }
            }
            else {

            }

            return 0;
        }

        virtual ResCodeEnumType Work(::eprosima::fastdds::dds::DataReader *reader, void *userData)
        {
            (void)reader;

            T o;
            if (queue_.wait_dequeue_timed(o, 50))
            {
                 return dp_(std::move(o), userData);
            }

            return RC_WaitMoreTime;
        }

    protected:
        A dp_;
        Q queue_;
    };
}


#define INIT_SUB_PTR(OutSubPtr, OutProcessorPtr, MsgType, domainId, InitParamPtr, ListnerPtr)                  \
auto rr__workerptr = std::make_shared<::bitbot::ReadWorkerTpl<MsgType, ::msgproc::MsgType##Processor>>(16);      \
OutProcessorPtr = rr__workerptr->GetProcessor();\
OutSubPtr= std::make_shared<::bitbot::BackSubscriber>(domainId, new MsgType##PubSubType, rr__workerptr, ListnerPtr);                   \
OutSubPtr->InitParam(InitParamPtr)

#define SIMPLE_INIT_SUB_PTR(OutSubPtr, MsgType, domainId, InitParamPtr)                  \
    auto rr__workerptr = std::make_shared<::bitbot::ReadWorkerTpl<MsgType, ::msgproc::MsgType##Processor>>(16);      \
    OutSubPtr= std::make_shared<::bitbot::BackSubscriber>(domainId, new MsgType##PubSubType, rr__workerptr, std::make_shared<::bitbot::BackSubListener>(rr__workerptr));                   \
    OutSubPtr->InitParam(InitParamPtr)


#endif // KERNEL_DDS_SUB_TPL_H

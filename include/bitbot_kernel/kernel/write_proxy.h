#ifndef WRITE_PROXY_H
#define WRITE_PROXY_H

#include "kernel_dds_pub_tpl.hpp"

namespace bitbot
{
template<typename T, typename Q = moodycamel::BlockingReaderWriterCircularBuffer<T>>
struct PushDataAdaptor
{
    int operator()(std::shared_ptr<IWriteWorker> worker, T && data)
    {
        (static_cast<WriteWorkerTpl<T, Q> *>(worker.get()))->PushData(std::forward<T &&>(data));
        return 0;
    }
    // int operator()(IWriteWorker *worker, T && data)
    // {
    //     (static_cast<WriteWorkerTpl<T, Q> *>(worker))->PushData(std::forward<T &&>(data));
    //     return 0;
    // }
};
}

#endif // WRITE_PROXY_H

#ifndef KERNEL_DDS_PUB_LISTENER_BASE_H
#define KERNEL_DDS_PUB_LISTENER_BASE_H

#include "ddsforward.h"


#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

namespace bitbot
{
    class BackPubListener : public ::eprosima::fastdds::dds::DataWriterListener
    {
    public:

        BackPubListener();

        ~BackPubListener() override;

        void on_publication_matched(
                ::eprosima::fastdds::dds::DataWriter*,
                const ::eprosima::fastdds::dds::PublicationMatchedStatus& info) override;

        std::atomic_int matched_;
    };

}

#endif // KERNEL_DDS_PUB_LISTENER_BASE_H

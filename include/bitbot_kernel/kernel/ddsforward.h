#ifndef DDS_FWD_H
#define DDS_FWD_H

// #include "bitbot_kernel/kernel/kernel_data.hpp"
// #include "bitbot_kernel/utils/logger.h"
// #include "declarations/types.h"

// #include <fastdds/dds/domain/DomainParticipant.hpp>
// #include <fastdds/dds/domain/DomainParticipantFactory.hpp>

// #include <fastdds/dds/publisher/DataWriter.hpp>
// #include <fastdds/dds/publisher/DataWriterListener.hpp>
// #include <fastdds/dds/publisher/qos/DataWriterQos.hpp>
// #include <fastdds/dds/publisher/Publisher.hpp>

// #include <fastdds/dds/subscriber/DataReader.hpp>
// #include <fastdds/dds/subscriber/DataReaderListener.hpp>
// #include <fastdds/dds/subscriber/qos/DataReaderQos.hpp>
// #include <fastdds/dds/subscriber/Subscriber.hpp>

// #include <fastdds/dds/topic/TypeSupport.hpp>
// #include <fastdds/dds/topic/Topic.hpp>

namespace eprosima
{
    namespace fastdds
    {
        namespace dds
        {
            class DataWriter;
            class DataWriterListener;
            class DataWriterQos;
            class Publisher;

            class DataReader;
            class DataReaderListener;
            class DataReaderQos;
            class Subscriber;

            class DomainParticipantFactory;
            class DomainParticipant;
            class Topic;
            class TypeSupport;

            class PublicationMatchedStatus;
        } // namespace dds

    } // namespace fastdds

} // namespace eprosima

#endif // DDS_FWD_H

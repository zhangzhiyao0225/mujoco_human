#ifndef KERNEL_DDS_BASE_H
#define KERNEL_DDS_BASE_H

#include "kernel_dds_param.h"
#include "kernel_dds_pub_base.h"
#include "kernel_dds_sub_base.h"

namespace bitbot
{
  struct BackPubSubInitParam : public BackDdsPlayerInitParam
  {
      BackPubQosParam pubQos;
      BackSubQosParam subQos;
  };
  
}

#endif // KERNEL_DDS_BASE_H

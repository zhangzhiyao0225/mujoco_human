#ifndef DECLARATIONS_H
#define DECLARATIONS_H

#include "declarations/bitop.hpp"

namespace declarations
{
    template <typename T>
    struct RangePair
    {
        T min;
        T max;
    };

#define AT_SIM 0
#define AT_CTL 1
#define AT_SET 2
#define AT_UNK 3
#define AT_MAX 4

#define DF_POS_ENABLED 0
#define SET_DF_ENABLED(x) OP_SET_BIT(x, DF_POS_ENABLED)
#define SET_DF_DISABLED(x) OP_CLEAR_BIT(x, DF_POS_ENABLED)
#define GET_DF_ENABLED(x) OP_GET_BIT(x, DF_POS_ENABLED)

#define DF_POS_POWER 1
#define SET_DF_POWER_ON(x) OP_SET_BIT(x, DF_POS_POWER)
#define SET_DF_POWER_OFF(x) OP_CLEAR_BIT(x, DF_POS_POWER)
#define GET_DF_POWER(x) OP_GET_BIT(x, DF_POS_POWER)

#define DF_POS_DATA_SYNC 2
#define SET_DF_DATA_SYNC_ON(x) OP_SET_BIT(x, DF_POS_DATA_SYNC)
#define SET_DF_DATA_SYNC_OFF(x) OP_CLEAR_BIT(x, DF_POS_DATA_SYNC)
#define GET_DF_DATA_SYNC(x) OP_GET_BIT(x, DF_POS_DATA_SYNC)

#define DD_POS_EC 0
#define SET_DD_EC_ENABLED(x) OP_SET_BIT(x, DD_POS_EC)
#define SET_DD_EC_DISABLED(x) OP_CLEAR_BIT(x, DD_POS_EC)
#define GET_DD_EC_ENABLED(x) OP_GET_BIT(x, DD_POS_EC)

#define DD_POS_USB 1
#define SET_DD_USB_ENABLED(x) OP_SET_BIT(x, DD_POS_USB)
#define SET_DD_USB_DISABLED(x) OP_CLEAR_BIT(x, DD_POS_USB)
#define GET_DD_USB_ENABLED(x) OP_GET_BIT(x, DD_POS_USB)

} // namespace declarations

#endif

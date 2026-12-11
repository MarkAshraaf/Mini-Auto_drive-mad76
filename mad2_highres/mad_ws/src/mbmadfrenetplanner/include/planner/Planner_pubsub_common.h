// Copyright 2019 The MathWorks, Inc.
// Generated 25-Sep-2020 13:53:16
#ifndef _PLANNER_PUBSUB_COMMON_
#define _PLANNER_PUBSUB_COMMON_
#include "Planner_types.h"
#ifndef SET_QOS_VALUES
#define SET_QOS_VALUES(qosStruct, hist, dep, dur, rel)  \
    {                                                   \
        qosStruct.history = hist;                       \
        qosStruct.depth = dep;                          \
        qosStruct.durability = dur;                     \
        qosStruct.reliability = rel;                    \
    }
#endif
namespace ros2 {
    namespace matlab {
    }
}
#endif // _PLANNER_PUBSUB_COMMON_

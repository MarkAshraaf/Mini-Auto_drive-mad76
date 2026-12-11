#undef TRACEPOINT_PROVIDER
#define TRACEPOINT_PROVIDER ctrl

#undef TRACEPOINT_INCLUDE
#define TRACEPOINT_INCLUDE "ctrl-tp.hpp"

#if !defined(_CTRL_TP_HPP) || defined(TRACEPOINT_HEADER_MULTI_READ)
#define _CTRL_TP_HPP

#include <lttng/tracepoint.h>
#include <stdint.h>

TRACEPOINT_EVENT(
    ctrl,
    cp,
    TP_ARGS(
        uint8_t, senderArg,
        uint64_t, seqCtrArg
    ),
    TP_FIELDS(
        ctf_integer(uint8_t, sender, senderArg)
        ctf_integer(uint64_t, seqCtr, seqCtrArg)
    )
)

#endif /* _CTRL_TP_HPP */

#include <lttng/tracepoint-event.h>

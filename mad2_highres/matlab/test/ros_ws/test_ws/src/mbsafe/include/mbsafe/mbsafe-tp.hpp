#undef TRACEPOINT_PROVIDER
#define TRACEPOINT_PROVIDER mbsafe

#undef TRACEPOINT_INCLUDE
#define TRACEPOINT_INCLUDE "./mbsafe/mbsafe-tp.hpp"

#if !defined(_MBSAFE_TP_HPP) || defined(TRACEPOINT_HEADER_MULTI_READ)
#define _MBSAFE_TP_HPP

#include <lttng/tracepoint.h>
#include <stdint.h>

TRACEPOINT_EVENT(
    mbsafe,
    cp,
    TP_ARGS(
        uint64_t, seqCtrArg,
        uint64_t, cpIdArg,
        uint32_t*, uint32ArrayArg
    ),
    TP_FIELDS(
        ctf_integer(uint64_t, seqCtr, seqCtrArg)
        ctf_integer(uint64_t, cpId, cpIdArg)
        ctf_array(uint32_t, uint32Array, uint32ArrayArg, 8)
    )
)

#endif /* _MBSAFE_TP_HPP */

#include <lttng/tracepoint-event.h>

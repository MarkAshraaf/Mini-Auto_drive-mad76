#!/usr/bin/env python3

# MODBAS Safe
# convert LTTNG traces to csv format
#
# Copyright (C) 2021, Frank Traenkle, http://www.modbas.de

import babeltrace
import sys
    
def main(tracePath):
    # configure lttng log reading
    traceCollection = babeltrace.TraceCollection()
    traceCollection.add_trace(tracePath, 'ctf')

    # CSV header
    uint32ArrayLen = 0
    uint8ArrayLen = 0
    print('timestamp;cpId;seqCtr', end='')
    for i in range(0, uint32ArrayLen) :
        print(';uint32_'+str(i), end='')
    for i in range(0, uint8ArrayLen) :
        print(';uint8_'+str(i), end='')
    print()
    for event in traceCollection.events :
        print(str(event.timestamp) + ';' + str(event["cpId"]) + ';' + str(event["seqCtr"]), end='')
        for i in range(0, uint32ArrayLen) :
            print(';' + str(event["uint32Array"][i]), end='')
        for i in range(0, uint8ArrayLen) :
            print(';' + str(event["uint8Array"][i]), end='')
        print()

main(sys.argv[1])  

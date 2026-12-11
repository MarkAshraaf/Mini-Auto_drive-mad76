#!/usr/bin/env python3

# MODBAS Safe
# plots histogram of LTTNG checkpoints
#
# Copyright (C) 2019, Frank Traenkle, http://www.modbas.de

import babeltrace
import numpy as np
import matplotlib.pyplot as plt
import sys

def histplotTimespan(timeMat, eventNameList, i1, i2):
    # compute and plot timespans
    difftimeArr = timeMat[:,i2] - timeMat[:,i1]
    plt.hist(difftimeArr,  bins='auto')
    plt.grid()
    plt.legend([ eventNameList[i1] + '->' + eventNameList[i2] + ' min=' + str(min(difftimeArr)) + ' max=' + str(max(difftimeArr)) + ' avg=' + str(np.average(difftimeArr)) ])

def histplotActivationJitter(timeMat, eventNameList, i):
    # compute and plot 
    difftimeArr = timeMat[1:-1,i] - timeMat[0:-2,i]
    plt.hist(difftimeArr,  bins='auto')
    plt.grid()
    plt.legend([ eventNameList[i] + ' min=' + str(min(difftimeArr)) + ' max=' + str(max(difftimeArr)) + ' avg=' + str(np.average(difftimeArr)) ])
    
def main(tracePath):
     # configure lttng log reading
    traceCollection = babeltrace.TraceCollection()
    traceCollection.add_trace(tracePath, 'ctf')

    # determine log size
    minSeqCtr = sys.maxsize
    maxSeqCtr = -1
    minCpId = sys.maxsize
    maxCpId = -1
    for event in traceCollection.events :
#        print(event.name)
        seqCtr = event["seqCtr"]
        if seqCtr < minSeqCtr :
            minSeqCtr = seqCtr
        if seqCtr > maxSeqCtr :
            maxSeqCtr = seqCtr
        cpId = event["cpId"]
        if cpId > maxCpId :
            maxCpId = cpId
        if cpId < minCpId :
            minCpId = cpId

    # read timestamps
    print('minSeqCtr=' + str(minSeqCtr) + ' maxSeqCtr=' + str(maxSeqCtr))
    print('minCpId=' + str(minCpId) + ' maxCpId=' + str(maxCpId))
    timeMat = np.zeros((maxSeqCtr - minSeqCtr + 1,  maxCpId - minCpId + 1))
    eventNameList =  [ "" for i in range(minCpId, maxCpId+1) ]
    for event in traceCollection.events :
        seqCtr = event["seqCtr"]
        cpId = event["cpId"]
        eventNameList[cpId - minCpId] = event.name + str(cpId)
        timeMat[seqCtr - minSeqCtr, cpId - minCpId] = event.timestamp * 1e-3 # convert to microseconds
    
    # remove leading and ending rows with no timestamps
    rowArr = []
    for i in range(0,  timeMat.shape[0]) :
        if np.all(timeMat[i,:] > 0) and np.all(timeMat[i,1:-1] >= timeMat[i,0:-2]) :
            rowArr.append(i)
        else :
            print('row ' + str(i) + ' ' + str(timeMat[i,:]) + ' removed')
    print('total number of rows: ' + str(timeMat.shape[0]))
    nRemovedRows = timeMat.shape[0] - len(rowArr)
    print('number of removed rows: %d (%5.2f%%)' % (nRemovedRows, 100 * nRemovedRows / timeMat.shape[0]))
    print('number of remaining rows: ' + str(len(rowArr)))
    timeMat = timeMat[rowArr,:]

    # pairwise timespans
    plt.figure()
    for i in range(0, timeMat.shape[1]-1) :
        plt.subplot(timeMat.shape[1], 1, i+1)
        histplotTimespan(timeMat, eventNameList, i, i+1)
        
    # total timespan
    plt.subplot(timeMat.shape[1], 1, timeMat.shape[1])
    histplotTimespan(timeMat, eventNameList, 0, timeMat.shape[1]-1)
    
    # activation jitters
    plt.figure()
    for i in range(0, timeMat.shape[1]) :
        plt.subplot(timeMat.shape[1], 1, i+1)
        histplotActivationJitter(timeMat, eventNameList, i)
    
    plt.show()
    
# get the trace path from the first command line argument
# main'(/home/ftraenkle/lttng-traces/carlocate-session-20190917-185244/ust/uid/1000/64-bit')
main(sys.argv[1])
#main('/home/ftraenkle/lttng-traces/mad-session-20190921-110509/ust/uid/1000/64-bit')

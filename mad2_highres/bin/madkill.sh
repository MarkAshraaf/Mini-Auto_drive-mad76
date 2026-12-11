#!/bin/bash
# kills MAD system madkill.sh
# /bin/bash ~/mad2/bin/madkill.sh

#set -x
set +e
pkill -2 -f vision2.launch.py
iter=0
pid=$(pgrep -f vision2.launch.py)
while [ -n "$pid" -a $iter -lt 30 ]; do
    sleep 1
    iter=$((iter+1))
    pid=$(pgrep -f vision2.launch.py)
done
pid=$(pgrep -f vision2.launch.py)
while [ -n "$pid" ]; do
    kill -9 $pid
    sleep 1
    pid=$(pgrep -f vision2.launch.py)
done


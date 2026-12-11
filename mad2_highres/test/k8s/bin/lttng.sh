#!/bin/bash

#lttng-sessiond --daemonize
lttng create ctrl-session --live 1000000 --set-url net://localhost:5342
lttng enable-event --userspace ctrl:cp
lttng start
./ctrl $@

# lttng stop
# lttng destroy

# lttng-relayd
# lttng view
# babeltrace2 --input-format=lttng-live --output-format=text net://localhost/host/ABT-V-00027/ctrl-session

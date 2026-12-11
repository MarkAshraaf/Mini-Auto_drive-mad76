#!/bin/bash

lttng-relayd --daemonize
docker run -d --network=host --rm -it --name=ctrl-lttng0 ctrl-lttng
babeltrace2 --input-format=lttng-live --output-format=text net://localhost/host/ABT-V-00027/ctrl-session
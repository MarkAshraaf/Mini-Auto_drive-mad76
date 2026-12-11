#!/bin/bash

lttng-sessiond --daemonize
# lttng list --userspace
lttng create mad-session
lttng enable-event --userspace mbsafe:cp
lttng start
# lttng destroy

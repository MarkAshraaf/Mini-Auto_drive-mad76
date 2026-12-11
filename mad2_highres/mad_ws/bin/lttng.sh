#!/bin/bash

lttng-sessiond --daemonize
lttng create mad-session
lttng enable-event --userspace mbsafe:cp
lttng start
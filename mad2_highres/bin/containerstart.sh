#!/bin/bash

docker run --network host -e LAUNCH_FILE=locate.launch.py --ulimit rtprio=98 ftraenkle/mad2 &
docker run --network host -e LAUNCH_FILE=controller.launch.py --ulimit rtprio=98 ftraenkle/mad2 &
docker run --network host -e LAUNCH_FILE=simulation.launch.py --ulimit rtprio=98 ftraenkle/mad2 &
docker run --network host -e LAUNCH_FILE=simulation.launch.py --ulimit rtprio=98 ftraenkle/mad2 &


# Container beenden in File containerstop.sh
#docker kill $(docker ps -q)

# -it weglassen
#docker run -it --network host -e LAUNCH_FILE=simulation.launch.py --ulimit rtprio=98 ftraenkle/mad2

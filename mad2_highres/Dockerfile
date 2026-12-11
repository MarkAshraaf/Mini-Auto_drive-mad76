#FROM busybox

#CMD ["echo", "Hello World!"]

FROM ros:galactic-ros-core

ARG home
ENV home ${home}
ENV launchf=$LAUNCH_FILE

COPY mad_ws/ $home/mad2/mad_ws
COPY bin/ /home/bin

RUN rm -Rf mad_ws/src mad_ws/build

RUN apt-get update && apt-get install -y \
    libboost-system1.71.0 \
    libboost-log1.71.0 \
    liblttng-ust0

WORKDIR $home/mad2/mad_ws

CMD ["/home/bin/dockerstart.sh"]

#RUN export ROS_DOMAIN_ID=220
#SHELL ["/bin/bash", "install/setup.bash"]
#RUN source install/setup.bash
#RUN ros2 launch mbmadcar $launchf

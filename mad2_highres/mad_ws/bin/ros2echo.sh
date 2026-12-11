#!/bin/sh

gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/car0/sup0/carinputs > car0_carinputs0.csv"'
gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/car0/sup1/carinputs > car0_carinputs1.csv"'
gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/car0/gate0/token0 > car0_token0.csv"'
#gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/car0/channel0/faultinjection > faultinjection_ch0.csv"'
#gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/car0/channel1/faultinjection > faultinjection_ch1.csv"'
#gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/locate0/caroutputsext > car0_caroutputsext0.csv"'
#gnome-terminal -e 'bash -c "ros2 topic echo --csv /mad/locate1/caroutputsext > car0_caroutputsext1.csv"'

#!/bin/bash

gpio=$1
duty=$2

if [ $gpio -eq 12 ]; then
    pwm=0
    func="a0"
elif [ $gpio -eq 13 ]; then
    pwm=1
    func="a0"
elif [ $gpio -eq 18 ]; then
    pwm=2
    func="a3"
elif [ $gpio -eq 19 ]; then
    pwm=3
    func="a3"
fi

echo $pwm | sudo tee -a "/sys/class/pwm/pwmchip2/export"
echo "100000" | sudo tee -a "/sys/class/pwm/pwmchip2/pwm$pwm/period"
echo $duty | sudo tee -a "/sys/class/pwm/pwmchip2/pwm$pwm/duty_cycle"
echo "1" | sudo tee -a "/sys/class/pwm/pwmchip2/pwm$pwm/enable"
pinctrl set $gpio $func

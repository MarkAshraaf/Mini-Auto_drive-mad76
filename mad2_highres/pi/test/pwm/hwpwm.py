from rpi_hardware_pwm import HardwarePWM
import time

# https://pypi.org/project/rpi-hardware-pwm/

def start_pwm(ch, duty):
    pwm = HardwarePWM(pwm_channel=ch, hz=60, chip=2)          
    pwm.start(100) # full duty cycle
    pwm.change_duty_cycle(duty)
    pwm.change_frequency(100_000)
    return pwm

if __name__ == '__main__':
    pwm0 = start_pwm(0, 20) # GPIO12
    # pwm2 = start_pwm(2, 20) # GPIO18
    # pwm3 = start_pwm(3, 50) # GPIO19

    try: 
        while True: 
            time.sleep(1)
    except KeyboardInterrupt:        
        pwm0.stop()
        pwm2.stop()
        pwm3.stop()
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>
#include "MadPwmChannel.hpp"
#include "Checkpoint.hpp"
#include "CpMonitorDeadline.hpp"


int main(int argc, char** argv)
{
    const uint32_t period = 100000U;
    const uint32_t dt = 10U;
    Checkpoint cpTic(0U);
    Checkpoint cpTac(1U);
    CpMonitorDeadline cpMonitor(cpTic, cpTac);


    MadPwmChannel pwm13;
    if (!pwm13.init(13U, period, 20000U))
    {
        return EXIT_FAILURE;
    }
    
    MadPwmChannel pwm18;
    if (!pwm18.init(18U, period, 40000U))
    {
        return EXIT_FAILURE;
    }
    
    auto nextTick = std::chrono::steady_clock::now() + std::chrono::milliseconds(dt);
    uint32_t duty = 0U;
    for (;;) {
        std::this_thread::sleep_until(nextTick);
        nextTick += std::chrono::milliseconds(dt);
        cpTic.update();
        pwm18.setDutyCycle(duty);
        cpTac.update();
        cpMonitor.update();
        if (duty >= period) {
            std::cout << cpMonitor << std::endl;
            cpMonitor.reset();
            duty = 0U;
        } else {
            duty += period * dt / 1000U;
        }
    }
    

    getchar();

    pwm13.exit();
    pwm18.exit();
    return EXIT_SUCCESS;
}
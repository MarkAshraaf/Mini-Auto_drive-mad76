#pragma once

#include <cstdint>
#include <string>
#include <iostream>
#include <fstream>

const std::string PWM_PATH = "/sys/class/pwm/pwmchip2/";

class MadPwmChannel {
public:
    MadPwmChannel()
    {

    }

    ~MadPwmChannel()
    {
        exit();
    }

    bool init(const uint32_t gpio, const uint32_t period, const uint32_t duty) {
        uint32_t pwm = 0U;
        std::string func { "" };
        switch (gpio)
        {
            case 12U:
                pwm = 0U;
                func = "a0";
                break;
            case 13U:
                pwm = 1U;
                func = "a0";
                break;
            case 18U:  
                pwm = 2U;
                func = "a3";
                break;
            case 19U:
                pwm = 3U;
                func = "a3";
                break;
            default:
                std::cerr << "Error: invalid GPIO pin " << gpio << "for PWM output" << std::endl;
                return false;
        }

        system(("pinctrl set " + std::to_string(gpio) + " " + func).c_str());

        std::ofstream fsExport(PWM_PATH + "export");
        if (fsExport.is_open())
        {
            fsExport << pwm << std::endl;
            fsExport.close();
        }
        else
        {
            std::cerr << "Error: unable to open export file for GPIO pin " << gpio << std::endl;
            return false;
        }
        
        fsPeriod.open(PWM_PATH + "pwm" + std::to_string(pwm) + "/period");
        fsDutyCycle.open(PWM_PATH + "pwm" + std::to_string(pwm) + "/duty_cycle");
        fsEnable.open(PWM_PATH + "pwm" + std::to_string(pwm) + "/enable");
        
        if (!setPeriod(period) || !setDutyCycle(duty) || !setEnable(true))
        {
            return false;
        }

        return true;
    }


    bool setPeriod(const uint32_t period)
    {
        if (fsPeriod.is_open())
        {
            fsPeriod << period << std::endl;
        }
        else
        {
            std::cerr << "Error: period file is not opened" << std::endl;
            return false;
        }
        return true;
    }

    bool setDutyCycle(const uint32_t duty)
    {
        if (fsDutyCycle.is_open())
        {
            fsDutyCycle << duty << std::endl;
        }
        else
        {
            std::cerr << "Error: duty_cycle file is not opened" << std::endl;
            return false;
        }
        return true;
    }

    bool setEnable(const bool enable)
    {
        if (fsEnable.is_open())
        {
            fsEnable << (enable ? "1" : "0") << std::endl;
        }
        else
        {
            std::cerr << "Error: enable file is not opened" << std::endl;
            return false;
        }
        return true;
    }

    bool exit()
    {
        if (fsPeriod.is_open()) {
            fsPeriod.close();
        }
        if (fsDutyCycle.is_open()) {
            fsDutyCycle.close();
        }
        if (fsEnable.is_open()) {
            setEnable(false);
            fsEnable.close();
        }
        return true;
    }

private:
    std::ofstream fsPeriod;
    std::ofstream fsDutyCycle;
    std::ofstream fsEnable;
};

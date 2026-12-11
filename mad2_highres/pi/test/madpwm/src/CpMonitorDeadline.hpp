#pragma once

#include <iostream>
#include "Checkpoint.hpp"


class CpMonitorDeadline 
{
public:
    CpMonitorDeadline(Checkpoint& cpTic, Checkpoint& cpTac)
        : cpTic(cpTic), cpTac(cpTac)
    {
    }

    bool update()
    {
        ++ctr;
        std::chrono::duration<double> elapsed = cpTac.getTime() - cpTic.getTime();
        curval = elapsed.count();
        avgval = (avgval * static_cast<double>(ctr - 1U) + curval) / static_cast<double>(ctr);
        minval = (curval < minval) ? curval : minval;
        maxval = (curval > maxval) ? curval : maxval;

        return true;
    }

    bool reset()
    {
        ctr = 0U;
        curval = 0.0;
        minval = std::numeric_limits<double>::max();
        maxval = 0.0;
        avgval = 0.0;
        return true;
    }

    friend std::ostream& operator<<(std::ostream& os, const CpMonitorDeadline& m);

private:
    Checkpoint& cpTic;
    Checkpoint& cpTac;
    uint64_t ctr = 0U;
    double curval = 0.0;
    double minval = std::numeric_limits<double>::max();
    double maxval = 0.0;
    double avgval = 0.0;
};

std::ostream& operator<<(std::ostream& os, const CpMonitorDeadline& m)
{
    os << "deadline " << m.cpTic.getId() << "->" << m.cpTac.getId() << " ctr=" << m.ctr << " cur=" << m.curval << " min=" << m.minval << " max=" << m.maxval << " avg=" << m.avgval;
    return os;
}

    
#pragma once

#include <cstdint>
#include <chrono>

class Checkpoint {
public:
    Checkpoint(uint32_t id)
        : id(id)
    {
    }   

    bool update() {
        time = std::chrono::steady_clock::now();
        return true;
    }

    std::chrono::time_point<std::chrono::steady_clock>& getTime() {
        return time;
    }

    uint32_t getId() {
        return id;
    }

private:
    uint32_t id;
    std::chrono::time_point<std::chrono::steady_clock> time;
};
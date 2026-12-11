#include "ctrl-tp.hpp"
#include <thread>
#include <chrono>
#include <iostream>
#include <cstdint>

// sampling time
const auto Ts = std::chrono::milliseconds(100);

int main(int argc, char** argv)
{
    uint8_t senderId = 0U;
    if (argc > 1)
    {
        senderId = static_cast<uint8_t>(std::atoi(argv[1]));
    }
    std::cout << "senderId: " << static_cast<int>(senderId) << std::endl;
    uint64_t seqCtr = 0U;
    while (true)
    {
        tracepoint(ctrl, cp, senderId, seqCtr);
        std::cout << "seqCtr: " << seqCtr << std::endl;
        seqCtr++;
        std::this_thread::sleep_for(Ts);
    }

    return 0;
}
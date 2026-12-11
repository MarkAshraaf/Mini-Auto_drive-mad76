/**
  * MODBAS
  * mbsafe
  * Platform
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_PLATFORM_HPP_
#define MBSAFE_PLATFORM_HPP_

#include <string.h>
#include <stdio.h>
#include <sys/utsname.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <malloc.h>
#include <pthread.h>
#include <csignal>
#include <cstdint>
#include <string>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include <rclcpp/rclcpp.hpp>

namespace mbsafe
{

/**
 * @brief The Platform class provides general Linux routines.
 */
class Platform
{
public:
  static bool init(const size_t processMemorySize,
                   const bool realtime = true,
                   const bool initSyncBarrier = true) noexcept;

  static bool exit() noexcept
  {
    BOOST_LOG_TRIVIAL(info) << "Process terminated by user. Will stop all tasks and exit now ...";
    running = false;
    return true;
  }

  static bool isRunning() noexcept
  {
    return running && rclcpp::ok();
  }

  static void increaseTaskCount() noexcept;
  static void decreaseTaskCount() noexcept;

  static void waitForBarrier() noexcept
  {
    pthread_barrier_wait(&barrier);
  }

  static void logPagefaultCount(const std::string& message, const std::string& allowedMaj, const std::string& allowedMin) noexcept;
  static bool setPrio(const int sched, const int priority) noexcept;

  template <size_t StackSize> static bool prefaultStack() noexcept
  {
    volatile char buffer[StackSize];

    for (size_t idx = 0U; idx < StackSize; idx += static_cast<size_t>(sysconf(_SC_PAGESIZE))) {
      buffer[idx] += 1;
    }

    return true;
  }


private:
  static uint32_t taskCount;
  static bool running;
  static bool initSyncBarrier;
  static pthread_barrier_t barrier;

  static bool prefaultStack(const size_t stackSize) noexcept;
  static void sigintCallbackHandler(const int) noexcept;
  static void sigusr1CallbackHandler(const int) noexcept;
  static bool initLogging() noexcept;
  static bool checkPreemptRt() noexcept;
  static bool configureMallocBehavior() noexcept;
  static bool prefaultProcessMemory(const size_t processMemorySize) noexcept;
};
}

#endif

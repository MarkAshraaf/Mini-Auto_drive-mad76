/**
  * MODBAS
  * mbmadfaultswitch
  * Camera Exposure Test
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <gtest/gtest.h>
#include <rclcpp/rclcpp.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/GtestFile.hpp"



int main(int argc, char** argv)
{
  boost::log::core::get()->set_filter(
          boost::log::trivial::severity >= boost::log::trivial::info
          );
  int ret = EXIT_FAILURE;
  rclcpp::init(argc, argv);
  testing::InitGoogleTest(&argc, argv);
  mbsafe::GtestFile::init("reactiontime.csv");
  mbsafe::GtestFile::stream() << "iter;testname;reactiontime";
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    ret = RUN_ALL_TESTS();
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();
  return ret;
}

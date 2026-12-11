/**
  * MODBAS
  * madcar
  * RcNode
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <rclcpp/rclcpp.hpp>
#include "mbsafe/Platform.hpp"
#include "RcNode.hpp"

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<mbmad::RcNode> node = std::make_shared<mbmad::RcNode>();
    if (node->init()) {
      rclcpp::spin(node);
    }
    node->exit();
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}

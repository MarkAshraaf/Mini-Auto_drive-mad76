/**
  * MODBAS
  * mbmadsafe
  * Google Tests
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  */

#include <gtest/gtest.h>
#include "mbsafe/GtestFile.hpp"

int main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  mbsafe::GtestFile::init("safetest.csv");
  mbsafe::GtestFile::stream() << "iter;testname;result";
  int ret = RUN_ALL_TESTS();
  mbsafe::GtestFile::exit();

  return ret;
}

/**
  * MODBAS
  * mbsafe
  * GtestFile for iteration result outputs
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  */

#pragma once

#include <gtest/gtest.h>
#include <string>
#include <iostream>
#include <fstream>

namespace mbsafe
{
/**
 * @brief The GtestFile class provides stream for iteration result outputs.
 */
class GtestFile
{
public:

  class IterationListener : public ::testing::EmptyTestEventListener
  {
  public:
    void OnTestIterationStart(const ::testing::UnitTest&,
                              int iteration) override {
      gtestIter = iteration;
    }

    void OnTestStart(const ::testing::TestInfo& info) override
    {
      GtestFile::stream().flush();
      GtestFile::stream() << std::endl << gtestIter << ";" << info.test_case_name() << "." << info.name() << ";";
    }

  private:
    int gtestIter = 0;
  };


  static void init(const std::string& filename)
  {
    fstream.open(filename);
    ::testing::UnitTest::GetInstance()->listeners().Append(new IterationListener);
  }

  static void exit()
  {
    fstream << std::endl;
    fstream.close();
  }

  static std::ofstream& stream()
  {
    return fstream;
  }

private:
  static std::ofstream fstream;
};

}

/**
  * @brief C++ class GtestFile of MBSAFE testing
  *    
  * Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
  * 
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms 
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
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

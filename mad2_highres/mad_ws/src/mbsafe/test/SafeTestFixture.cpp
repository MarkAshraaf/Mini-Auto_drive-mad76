/**
  * @brief Google tests of MBSAFE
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

#include <gtest/gtest.h>
#include "mbsafe/SingleHealth.hpp"
#include "mbsafe/GtestFile.hpp"
#include <iostream>

using namespace mbsafe;
extern int gtestIter;

/**
* @brief Safe Switch Test Fixture
*/
class SafeTestFixture : public ::testing::Test
{
public:
  SafeTestFixture()
  {
  }

protected:

  /**
  * @brief SetUp
  */
  virtual void SetUp()
  {
  }

  /**
  * @brief TearDown
  */
  virtual void TearDown()
  {
    GtestFile::stream() << 3.141;
  }
};

TEST_F(SafeTestFixture, SingleHealthError)
{
  SingleHealth health { "test" };

  ASSERT_TRUE(health.health());
  health.update(false, "status", "error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), 1UL);
  health.update(true, "status", "no error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), 2UL);
  health.recover();
  ASSERT_TRUE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), 2UL);
  health.reset();
  ASSERT_TRUE(health.health());
  ASSERT_EQ(health.errorCount(), 0UL);
  ASSERT_EQ(health.measureCount(), 0UL);
}

TEST_F(SafeTestFixture, SingleHealthDebounceError)
{
  const int32_t debounceMax { 2 };
  SingleHealth health { "test", debounceMax };

  ASSERT_TRUE(health.health());
  for (int32_t idx = 0; idx < debounceMax - 1; ++idx) {
    health.update(false, "status", "error");
    ASSERT_TRUE(health.health());
    ASSERT_EQ(health.errorCount(), 0UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(idx + 1));
  }
  health.update(true, "status", "no error");
  ASSERT_TRUE(health.health());
  ASSERT_EQ(health.errorCount(), 0UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceMax));
  for (int32_t idx = 0; idx < debounceMax; ++idx) {
    health.update(false, "status", "error");
    ASSERT_TRUE(health.health());
    ASSERT_EQ(health.errorCount(), 0UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceMax + idx + 1));
  }
  health.update(false, "status", "error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(2 * debounceMax + 1));
}

TEST_F(SafeTestFixture, SingleHealthDebounceAutorecover)
{
  const int32_t debounceMax { 2 };
  SingleHealth health { "test", 0, debounceMax };

  ASSERT_TRUE(health.health());
  health.update(false, "status", "error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), 1UL);
  for (int32_t idx = 0; idx < debounceMax - 1; ++idx) {
    health.update(true, "status", "no error");
    ASSERT_FALSE(health.health());
    ASSERT_EQ(health.errorCount(), 1UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(idx + 2));
  }
  health.update(false, "status", "error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 2UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceMax + 1));
  for (int32_t idx = 0; idx < debounceMax; ++idx) {
    health.update(true, "status", "no error");
    ASSERT_FALSE(health.health());
    ASSERT_EQ(health.errorCount(), 2UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceMax + idx + 2));
  }
  health.update(true, "status", "no error");
  ASSERT_TRUE(health.health());
  ASSERT_EQ(health.errorCount(), 2UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(2 * debounceMax + 2));
}

TEST_F(SafeTestFixture, SingleHealthDebounceErrorDebounceAutorecover)
{
  const int32_t debounceErrorMax { 2 };
  const int32_t debounceRecoverMax { 3 };
  SingleHealth health { "test", debounceErrorMax, debounceRecoverMax };

  ASSERT_TRUE(health.health());
  for (int32_t idx = 0; idx < debounceErrorMax; ++idx) {
    health.update(false, "status", "error");
    ASSERT_TRUE(health.health());
    ASSERT_EQ(health.errorCount(), 0UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(idx + 1));
  }
  health.update(false, "status", "error");
  ASSERT_FALSE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceErrorMax + 1));
  for (int32_t idx = 0; idx < debounceRecoverMax; ++idx) {
    health.update(true, "status", "no error");
    ASSERT_FALSE(health.health());
    ASSERT_EQ(health.errorCount(), 1UL);
    ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceErrorMax + idx + 2));
  }
  health.update(true, "status", "no error");
  ASSERT_TRUE(health.health());
  ASSERT_EQ(health.errorCount(), 1UL);
  ASSERT_EQ(health.measureCount(), static_cast<uint64_t>(debounceErrorMax + debounceRecoverMax + 2));
}

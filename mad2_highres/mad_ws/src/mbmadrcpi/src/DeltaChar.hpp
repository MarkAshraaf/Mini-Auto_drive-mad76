/**
  * @brief Invert steering signal characteristic for RC car
  *    
  * Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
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

#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>
#include <boost/tokenizer.hpp>
#include <boost/log/trivial.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <filesystem>
#include "mbmad/CarParameters.hpp"

namespace mbmad
{

  class DeltaChar
  {
  public:
    DeltaChar() noexcept
    {
    }
    
    ~DeltaChar() noexcept = default;

    void init(uint8_t carid)
    {
      const std::size_t idVmax = 1;
      const std::size_t idDelta = 3;
      const std::size_t idDeltan = 4;
      std::string hostname = getHostName();
      if (!hostname.empty()) {
        std::filesystem::path sharedir = ament_index_cpp::get_package_share_directory("mbmadcar");
        std::ostringstream caridStream;
        caridStream << std::setw(2) << std::setfill('0') << static_cast<int>(carid);
        std::string path = hostname + "_" + caridStream.str() + ".csv";
        std::filesystem::path filename = sharedir / "data" / path;
        std::vector<std::vector<float>> data;
        if (readCsvBoost(filename.string(), data)) {
          for (const auto& row : data) {
            if (row.size() > idDeltan) {
              const float vmax = row.at(idVmax);
              const float delta = row.at(idDelta);
              const float deltan = row.at(idDeltan);
              // filter data
              if (vmax > 0.0F && deltan >= -CarParameters::p()->deltanMax && deltan <= CarParameters::p()->deltanMax) {
                charDelta.push_back(delta);
                charDeltan.push_back(deltan);
              }              
            } else {
              BOOST_LOG_TRIVIAL(warning) << "Invalid row in steering characteristic file " << path;
            }
          }
          BOOST_LOG_TRIVIAL(info) << "Loaded steering characteristic from " << path;
        } else {
          BOOST_LOG_TRIVIAL(warning) << "Failed to load steering characteristic from " << path;
        }
      } else {
        BOOST_LOG_TRIVIAL(warning) << "Hostname not available, cannot load steering characteristic";
      }
    }

    float interp(const float deltanRequest) const
    {
      float deltan = deltanRequest;
      if (charDelta.empty() || charDeltan.empty() || charDelta.size() != charDeltan.size()) {
        return deltan;
      }

      const float delta = deltanRequest * CarParameters::p()->deltaMax / CarParameters::p()->deltanMax;

      if (charDelta.size() == 1U) {
        deltan = charDeltan.front();
      } else if (delta <= charDelta.front()) {
        const float x0 = charDelta.at(0);
        const float x1 = charDelta.at(1);
        const float y0 = charDeltan.at(0);
        const float y1 = charDeltan.at(1);
        const float slope = (y1 - y0) / (x1 - x0);
        deltan = y0 + slope * (delta - x0);
      } else if (delta >= charDelta.back()) {
        const std::size_t last = charDelta.size() - 1U;
        const float x0 = charDelta.at(last - 1U);
        const float x1 = charDelta.at(last);
        const float y0 = charDeltan.at(last - 1U);
        const float y1 = charDeltan.at(last);
        const float slope = (y1 - y0) / (x1 - x0);
        deltan = y1 + slope * (delta - x1);
      } else {
        for (std::size_t i = 1; i < charDelta.size(); ++i) {
          if (delta < charDelta.at(i)) {
            const float x0 = charDelta.at(i - 1U);
            const float x1 = charDelta.at(i);
            const float y0 = charDeltan.at(i - 1U);
            const float y1 = charDeltan.at(i);
            deltan = y0 + (y1 - y0) * (delta - x0) / (x1 - x0);
            break;
          }
        }
      }
      if (deltan < -1.0f) {
        deltan = -1.0f;
      } else if (deltan > 1.0f) {
        deltan = 1.0f;
      }
      return deltan;
    }

  private:
    std::vector<float> charDelta;
    std::vector<float> charDeltan;

    std::string getHostName() noexcept
    {
      long host_name_max = sysconf(_SC_HOST_NAME_MAX);
      if (host_name_max <= 0) {
        host_name_max = 256;
      }

      std::vector<char> hostname(static_cast<std::size_t>(host_name_max));
      if (gethostname(hostname.data(), hostname.size()) == 0) {
        return std::string{hostname.data()};
      } else {
        BOOST_LOG_TRIVIAL(info) << "hostname not available: " << strerror(errno);
        return std::string{""};
      }
    }

    bool readCsvBoost(const std::string& path, std::vector<std::vector<float>>& data) noexcept
    {
      bool ret = false;
      std::ifstream file;
      
      file.open(path);

      if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;

            boost::tokenizer<boost::char_separator<char>> tok(line, boost::char_separator<char>(",; \t"));
            std::vector<float> row;

            for (const auto& cell : tok) {
                try {
                    row.push_back(std::stod(cell));
                } catch (...) {
                    row.push_back(std::nan(""));
                }
            }

            data.push_back(row);
        }
        file.close();

        ret = true;
      } else {
        BOOST_LOG_TRIVIAL(info) << "Failed to open file: " << path;
      }
      return ret;
    }
  };

}
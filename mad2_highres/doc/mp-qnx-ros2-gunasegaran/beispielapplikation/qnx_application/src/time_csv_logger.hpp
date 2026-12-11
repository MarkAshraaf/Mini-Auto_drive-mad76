
#ifndef SCALAR_PRODUCT_SCALAR_PRODUCT_SRC_TIME_CSV_LOGGER_HPP_
#define SCALAR_PRODUCT_SCALAR_PRODUCT_SRC_TIME_CSV_LOGGER_HPP_

#include <string>
#include <chrono>
#include <iostream>
#include <fstream>

class TimeCsvLogger
{
public:
  TimeCsvLogger(std::string csv_filename, std::string sep = ",");

  ~TimeCsvLogger();

  void add_measurement(std::chrono::time_point<std::chrono::system_clock> t_request_sent,
                       std::chrono::time_point<std::chrono::system_clock> t_request_received,
                       std::chrono::time_point<std::chrono::system_clock> t_response_sent,
                       std::chrono::time_point<std::chrono::system_clock> t_response_received);

  void add_measurement(long t_request_sent,
                       long t_request_received,
                       long t_response_sent,
                       long t_response_received);

private:
  std::string csv_filename_;
  std::ofstream csv_file_;
  std::string separator_;
};

#endif //SCALAR_PRODUCT_SCALAR_PRODUCT_SRC_TIME_CSV_LOGGER_HPP_
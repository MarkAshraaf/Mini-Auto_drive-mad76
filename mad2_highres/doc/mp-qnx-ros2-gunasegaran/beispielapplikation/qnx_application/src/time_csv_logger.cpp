#include "time_csv_logger.hpp"

#include <utility>

TimeCsvLogger::TimeCsvLogger(std::string csv_filename, std::string sep)
    : csv_filename_(std::move(csv_filename)), separator_(std::move(sep))
{
  csv_file_.open(csv_filename_);
  csv_file_ << "Request sent,Request received,Response sent,Response received" << std::endl;
}

void TimeCsvLogger::add_measurement(std::chrono::time_point<std::chrono::system_clock> t_request_sent,
                                    std::chrono::time_point<std::chrono::system_clock> t_request_received,
                                    std::chrono::time_point<std::chrono::system_clock> t_response_sent,
                                    std::chrono::time_point<std::chrono::system_clock> t_response_received)
{
  add_measurement(
      t_request_sent.time_since_epoch().count(),
      t_request_received.time_since_epoch().count(),
      t_response_sent.time_since_epoch().count(),
      t_response_received.time_since_epoch().count());
}

void TimeCsvLogger::add_measurement(long t_request_sent,
                                    long t_request_received,
                                    long t_response_sent,
                                    long t_response_received)
{
  csv_file_ << t_request_sent << separator_
            << t_request_received << separator_
            << t_response_sent << separator_
            << t_response_received
            << std::endl;
}

TimeCsvLogger::~TimeCsvLogger()
{
  csv_file_.close();
}
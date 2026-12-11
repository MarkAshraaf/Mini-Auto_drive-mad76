/**
  * MODBAS
  * mbsafe
  * Health
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_HEALTH_HPP_
#define MBSAFE_HEALTH_HPP_

#include <cstdint>
#include <string>

namespace mbsafe {

class Health
{
public:
  Health() = delete;

  explicit Health(const std::string& name)
    : name_ { name }
  {
  }

  virtual ~Health()
  {
  }

  virtual void recover() = 0;

  virtual void reset() = 0;

  virtual bool health() const = 0;

  virtual uint64_t measureCount() const = 0;

  virtual uint64_t errorCount() const = 0;

  const std::string& name()
  {
    return name_;
  }

  virtual std::string status() const = 0;

  virtual std::string lastError() const = 0;

protected:
  const std::string name_;
};

}

#endif

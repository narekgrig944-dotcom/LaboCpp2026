#ifndef TIMEEXCEPTION_H
#define TIMEEXCEPTION_H

#include <string>
#include "Exception.h"

namespace planning
{
  class TimeException : public Exception
  {
  private:
    int code;

  public:
    static const int INVALID_HOUR;
    static const int INVALID_MINUTE;
    static const int OVERFLOW;

    TimeException();
    TimeException(const std::string& m, int c);
    TimeException(const TimeException& e);
    virtual ~TimeException();

    void setCode(int c);
    int getCode() const;
  };
}

#endif

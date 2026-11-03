#ifndef TIMINGEXCEPTION_H
#define TIMINGEXCEPTION_H

#include <string>
#include "Exception.h"

namespace planning
{
  class TimingException : public Exception
  {
  private:
    int code;

  public:
    static const int INVALID_DAY;
    static const int NO_TIMING;

    TimingException();
    TimingException(const std::string& m, int c);
    TimingException(const TimingException& e);
    virtual ~TimingException();

    void setCode(int c);
    int getCode() const;
  };
}

#endif

#include "TimeException.h"
using namespace std;

namespace planning
{
  const int TimeException::INVALID_HOUR   = 1;
  const int TimeException::INVALID_MINUTE = 2;
  const int TimeException::OVERFLOW       = 3;

  TimeException::TimeException() : Exception()
  {
    code = 0;
  }

  TimeException::TimeException(const string& m, int c) : Exception(m)
  {
    code = c;
  }

  TimeException::TimeException(const TimeException& e) : Exception(e)
  {
    code = e.code;
  }

  TimeException::~TimeException()
  {
  }

  void TimeException::setCode(int c) { code = c; }
  int TimeException::getCode() const { return code; }
}

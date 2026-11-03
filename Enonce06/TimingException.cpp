#include "TimingException.h"
using namespace std;

namespace planning
{
  const int TimingException::INVALID_DAY = 1;
  const int TimingException::NO_TIMING   = 2;

  TimingException::TimingException() : Exception()
  {
    code = 0;
  }

  TimingException::TimingException(const string& m, int c) : Exception(m)
  {
    code = c;
  }

  TimingException::TimingException(const TimingException& e) : Exception(e)
  {
    code = e.code;
  }

  TimingException::~TimingException()
  {
  }

  void TimingException::setCode(int c) { code = c; }
  int TimingException::getCode() const { return code; }
}

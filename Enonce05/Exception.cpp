#include "Exception.h"
using namespace std;

namespace planning
{
  Exception::Exception()
  {
  }

  Exception::Exception(const string& m) : message(m)
  {
  }

  Exception::Exception(const Exception& e) : message(e.message)
  {
  }

  Exception::~Exception()
  {
  }

  void Exception::setMessage(const string& m) { message = m; }
  string Exception::getMessage() const        { return message; }
}

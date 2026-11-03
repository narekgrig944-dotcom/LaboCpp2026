#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <string>

namespace planning
{
  class Exception
  {
  private:
    std::string message;

  public:
    Exception();
    Exception(const std::string& m);
    Exception(const Exception& e);
    virtual ~Exception();

    void setMessage(const std::string& m);
    std::string getMessage() const;
  };
}

#endif

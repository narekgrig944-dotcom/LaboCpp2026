#include "XmlFileSerializerException.h"
using namespace std;

namespace planning
{
  const int XmlFileSerializerException::NOT_ALLOWED    = 1;
  const int XmlFileSerializerException::FILE_NOT_FOUND = 2;
  const int XmlFileSerializerException::END_OF_FILE    = 3;

  XmlFileSerializerException::XmlFileSerializerException() : Exception()
  {
    code = 0;
  }

  XmlFileSerializerException::XmlFileSerializerException(const string& m, int c) : Exception(m)
  {
    code = c;
  }

  XmlFileSerializerException::XmlFileSerializerException(const XmlFileSerializerException& e) : Exception(e)
  {
    code = e.code;
  }

  XmlFileSerializerException::~XmlFileSerializerException()
  {
  }

  void XmlFileSerializerException::setCode(int c) { code = c; }
  int XmlFileSerializerException::getCode() const { return code; }
}

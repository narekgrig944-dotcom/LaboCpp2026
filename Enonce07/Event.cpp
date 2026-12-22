#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <string>
#include "Event.h"
#include "TimingException.h"
using namespace std;

namespace planning
{
  int Event::currentCode = 1;

  Event::Event()
  {
    cout << ">>> Constructeur par defaut Event <<<" << endl;
    code = 0;
    title = nullptr;
    timing = nullptr;
  }

  Event::Event(int c, const char* t)
  {
    cout << ">>> Constructeur d'initialisation Event <<<" << endl;
    title = nullptr;
    timing = nullptr;
    setCode(c);
    setTitle(t);
  }

  Event::Event(const Event& e)
  {
    cout << ">>> Constructeur de copie Event <<<" << endl;
    title = nullptr;
    timing = nullptr;
    setCode(e.code);
    if (e.title) setTitle(e.title);
    if (e.timing) setTiming(*e.timing);
  }

  Event::~Event()
  {
    cout << ">>> Destructeur Event <<<" << endl;
    if (title) delete [] title;
    if (timing) delete timing;
  }

  void Event::setCode(int c)
  {
    code = c;
  }

  void Event::setTitle(const char* t)
  {
    if (title) delete [] title;
    title = new char[strlen(t) + 1];
    strcpy(title, t);
  }

  void Event::setTiming(const Timing& t)
  {
    if (timing) delete timing;
    timing = new Timing(t);
  }

  int Event::getCode() const
  {
    return code;
  }

  const char* Event::getTitle() const
  {
    return title;
  }

  const Timing& Event::getTiming() const
  {
    if (timing == nullptr)
      throw TimingException("Cet evenement n'est pas planifie !", TimingException::NO_TIMING);
    return *timing;
  }

  string Event::toString() const
  {
    string s = "Code = " + to_string(code) + ", Title = ";
    if (title) s += title;
    else       s += "(vide)";
    s += ", Timing = ";
    if (timing) s += timing->toString();
    else        s += "(vide)";
    return s;
  }

  void Event::display() const
  {
    cout << toString();
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Serialisation / deserialisation (XML)
  /////////////////////////////////////////////////////////////////////////////////////////////
  ostream& operator<<(ostream& os, const Event& e)
  {
    os << "<Event>" << endl;
    os << "<code>" << endl << e.code << endl << "</code>" << endl;
    os << "<title>" << endl;
    if (e.title) os << e.title;
    os << endl << "</title>" << endl;
    if (e.timing != nullptr)
      os << "<timing>" << endl << *e.timing << endl << "</timing>" << endl;
    os << "</Event>";
    return os;
  }

  istream& operator>>(istream& is, Event& e)
  {
    string line;

    getline(is, line);                // <Event>
    getline(is, line);                // <code>
    getline(is, line);                // valeur du code
    e.setCode(atoi(line.c_str()));
    getline(is, line);                // </code>
    getline(is, line);                // <title>
    getline(is, line);                // valeur du titre
    e.setTitle(line.c_str());
    getline(is, line);                // </title>
    getline(is, line);                // <timing> ou </Event>

    if (line == "<timing>")
    {
      Timing timing;
      is >> timing;                   // l'operateur >> de Timing
      e.setTiming(timing);
      getline(is, line);              // </timing>
      getline(is, line);              // </Event>
    }
    else if (e.timing != nullptr)     // pas de balise <timing> : l'Event n'est pas planifie
    {
      delete e.timing;
      e.timing = nullptr;
    }
    return is;
  }
}

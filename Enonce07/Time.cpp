#include <iostream>
#include <string>
#include <stdlib.h>
#include "Time.h"
#include "TimeException.h"
using namespace std;

namespace planning
{
  // Verifie qu'un nombre de minutes (depuis 0h00) reste dans la journee, sinon lance OVERFLOW
  static int checkTotal(int total)
  {
    if (total < 0 || total > 23 * 60 + 59)
      throw TimeException("Depassement : le resultat doit etre compris entre 0h00 et 23h59 !", TimeException::OVERFLOW);
    return total;
  }

  Time::Time()
  {
    cout << ">>> Constructeur par defaut Time <<<" << endl;
    hour = 0;
    minute = 0;
  }

  Time::Time(int h, int m)
  {
    cout << ">>> Constructeur d'initialisation Time (instant) <<<" << endl;
    setHour(h);
    setMinute(m);
  }

  Time::Time(int duration)
  {
    cout << ">>> Constructeur d'initialisation Time (duree) <<<" << endl;
    setHour(duration / 60);
    setMinute(duration % 60);
  }

  Time::Time(const Time& t)
  {
    cout << ">>> Constructeur de copie Time <<<" << endl;
    hour = t.hour;
    minute = t.minute;
  }

  Time::~Time()
  {
    cout << ">>> Destructeur Time <<<" << endl;
  }

  void Time::setHour(int h)
  {
    if (h < 0 || h > 23)
      throw TimeException("Heure invalide : elle doit etre comprise entre 0 et 23 !", TimeException::INVALID_HOUR);
    hour = h;
  }

  void Time::setMinute(int m)
  {
    if (m < 0 || m > 59)
      throw TimeException("Minute invalide : elle doit etre comprise entre 0 et 59 !", TimeException::INVALID_MINUTE);
    minute = m;
  }

  int Time::getHour() const   { return hour; }
  int Time::getMinute() const { return minute; }

  string Time::toString() const
  {
    string s = to_string(hour) + "h";
    if (minute < 10) s += "0";
    s += to_string(minute);
    return s;
  }

  void Time::display() const
  {
    cout << toString();
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateur d'affectation
  /////////////////////////////////////////////////////////////////////////////////////////////
  Time& Time::operator=(const Time& t)
  {
    hour = t.hour;
    minute = t.minute;
    return *this;
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateurs + et - (le resultat est un nouvel objet, l'objet de gauche n'est pas modifie)
  /////////////////////////////////////////////////////////////////////////////////////////////
  Time Time::operator+(int m) const
  {
    return Time(checkTotal(hour * 60 + minute + m));
  }

  Time Time::operator+(const Time& t) const
  {
    return Time(checkTotal(hour * 60 + minute + t.hour * 60 + t.minute));
  }

  Time Time::operator-(int m) const
  {
    return Time(checkTotal(hour * 60 + minute - m));
  }

  Time Time::operator-(const Time& t) const
  {
    return Time(checkTotal(hour * 60 + minute - (t.hour * 60 + t.minute)));
  }

  Time operator+(int m, const Time& t)
  {
    return t + m;
  }

  Time operator-(int m, const Time& t)
  {
    return Time(checkTotal(m - (t.hour * 60 + t.minute)));
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateurs de comparaison
  /////////////////////////////////////////////////////////////////////////////////////////////
  bool Time::operator<(const Time& t) const
  {
    return hour * 60 + minute < t.hour * 60 + t.minute;
  }

  bool Time::operator>(const Time& t) const
  {
    return hour * 60 + minute > t.hour * 60 + t.minute;
  }

  bool Time::operator==(const Time& t) const
  {
    return hour * 60 + minute == t.hour * 60 + t.minute;
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateurs << et >>
  /////////////////////////////////////////////////////////////////////////////////////////////
  ostream& operator<<(ostream& os, const Time& t)
  {
    os << "<Time>" << endl;
    os << "<hour>" << endl << t.hour << endl << "</hour>" << endl;
    os << "<minute>" << endl << t.minute << endl << "</minute>" << endl;
    os << "</Time>";
    return os;
  }

  istream& operator>>(istream& is, Time& t)
  {
    string line;
    int h, m;

    getline(is, line);                // <Time>
    getline(is, line);                // <hour>
    getline(is, line);                // valeur de l'heure
    h = atoi(line.c_str());
    getline(is, line);                // </hour>
    getline(is, line);                // <minute>
    getline(is, line);                // valeur des minutes
    m = atoi(line.c_str());
    getline(is, line);                // </minute>
    getline(is, line);                // </Time>

    // On verifie les deux valeurs avant de modifier t, pour ne jamais le laisser a moitie modifie
    if (h < 0 || h > 23)
      throw TimeException("Heure invalide : elle doit etre comprise entre 0 et 23 !", TimeException::INVALID_HOUR);
    if (m < 0 || m > 59)
      throw TimeException("Minute invalide : elle doit etre comprise entre 0 et 59 !", TimeException::INVALID_MINUTE);
    t.hour = h;
    t.minute = m;
    return is;
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateurs ++ et -- (30 minutes)
  /////////////////////////////////////////////////////////////////////////////////////////////
  Time& Time::operator++()
  {
    *this = *this + 30;
    return *this;
  }

  Time Time::operator++(int)
  {
    Time temp(*this);
    *this = *this + 30;
    return temp;
  }

  Time& Time::operator--()
  {
    *this = *this - 30;
    return *this;
  }

  Time Time::operator--(int)
  {
    Time temp(*this);
    *this = *this - 30;
    return temp;
  }
}

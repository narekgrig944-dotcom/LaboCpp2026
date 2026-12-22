#include <iostream>
#include "Timing.h"
#include "TimingException.h"
using namespace std;

namespace planning
{
  const string Timing::MONDAY    = "Lundi";
  const string Timing::TUESDAY   = "Mardi";
  const string Timing::WEDNESDAY = "Mercredi";
  const string Timing::THURSDAY  = "Jeudi";
  const string Timing::FRIDAY    = "Vendredi";
  const string Timing::SATURDAY  = "Samedi";
  const string Timing::SUNDAY    = "Dimanche";

  Timing::Timing()
  {
    cout << ">>> Constructeur par defaut Timing <<<" << endl;
  }

  Timing::Timing(const string& d, const Time& s, const Time& dur) : start(s), duration(dur)
  {
    cout << ">>> Constructeur d'initialisation Timing <<<" << endl;
    setDay(d);
  }

  Timing::Timing(const Timing& t) : day(t.day), start(t.start), duration(t.duration)
  {
    cout << ">>> Constructeur de copie Timing <<<" << endl;
  }

  Timing::~Timing()
  {
    cout << ">>> Destructeur Timing <<<" << endl;
  }

  void Timing::setDay(const string& d)
  {
    if (d != MONDAY && d != TUESDAY && d != WEDNESDAY && d != THURSDAY && d != FRIDAY && d != SATURDAY && d != SUNDAY)
      throw TimingException("Jour invalide : ce n'est pas un jour de la semaine !", TimingException::INVALID_DAY);
    day = d;
  }

  void Timing::setStart(const Time& s)      { start = s; }
  void Timing::setDuration(const Time& dur) { duration = dur; }
  string Timing::getDay() const             { return day; }
  Time Timing::getStart() const             { return start; }
  Time Timing::getDuration() const          { return duration; }

  string Timing::toString() const
  {
    string s;
    if (day.empty()) s = "(vide)";
    else             s = day;
    s += " " + start.toString() + " (duree " + duration.toString() + ")";
    return s;
  }

  void Timing::display() const
  {
    cout << toString();
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Rang du jour dans la semaine (Lundi = 1 ... Dimanche = 7, 0 si jour inconnu)
  /////////////////////////////////////////////////////////////////////////////////////////////
  int Timing::dayRank() const
  {
    if (day == MONDAY)    return 1;
    if (day == TUESDAY)   return 2;
    if (day == WEDNESDAY) return 3;
    if (day == THURSDAY)  return 4;
    if (day == FRIDAY)    return 5;
    if (day == SATURDAY)  return 6;
    if (day == SUNDAY)    return 7;
    return 0;
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Operateurs de comparaison : jour, puis heure de debut, puis duree (le plus court est anterieur)
  /////////////////////////////////////////////////////////////////////////////////////////////
  bool Timing::operator<(const Timing& t) const
  {
    if (dayRank() != t.dayRank()) return dayRank() < t.dayRank();
    if (!(start == t.start))      return start < t.start;
    return duration < t.duration;
  }

  bool Timing::operator>(const Timing& t) const
  {
    return t < *this;
  }

  bool Timing::operator==(const Timing& t) const
  {
    return dayRank() == t.dayRank() && start == t.start && duration == t.duration;
  }

  /////////////////////////////////////////////////////////////////////////////////////////////
  // Serialisation / deserialisation (XML)
  /////////////////////////////////////////////////////////////////////////////////////////////
  ostream& operator<<(ostream& os, const Timing& t)
  {
    os << "<Timing>" << endl;
    os << "<day>" << endl << t.day << endl << "</day>" << endl;
    os << "<start>" << endl << t.start << endl << "</start>" << endl;
    os << "<duration>" << endl << t.duration << endl << "</duration>" << endl;
    os << "</Timing>";
    return os;
  }

  istream& operator>>(istream& is, Timing& t)
  {
    string line;

    getline(is, line);                // <Timing>
    getline(is, line);                // <day>
    getline(is, line);                // valeur du jour
    t.setDay(line);
    getline(is, line);                // </day>
    getline(is, line);                // <start>
    is >> t.start;                    // l'operateur >> de Time lit ses 8 lignes
    getline(is, line);                // </start>
    getline(is, line);                // <duration>
    is >> t.duration;
    getline(is, line);                // </duration>
    getline(is, line);                // </Timing>
    return is;
  }
}

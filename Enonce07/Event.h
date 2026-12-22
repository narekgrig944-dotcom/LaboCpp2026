#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <string>
#include "Timing.h"

namespace planning
{
  class Event
  {
  private:
    int     code;
    char*   title;
    Timing* timing;

  public:
    static int currentCode;

    Event();
    Event(int c, const char* t);
    Event(const Event& e);
    ~Event();

    void setCode(int c);
    void setTitle(const char* t);
    void setTiming(const Timing& t);
    int getCode() const;
    const char* getTitle() const;
    const Timing& getTiming() const;

    std::string toString() const;
    void display() const;

    friend std::ostream& operator<<(std::ostream& os, const Event& e);
    friend std::istream& operator>>(std::istream& is, Event& e);
  };
}

#endif

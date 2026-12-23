#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include "Timetable.h"
using namespace std;

Timetable::Timetable()
{
  cout << ">>> Constructeur par defaut Timetable <<<" << endl;
}

Timetable::~Timetable()
{
  cout << ">>> Destructeur Timetable <<<" << endl;
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Singleton
/////////////////////////////////////////////////////////////////////////////////////////////////
Timetable Timetable::instance;

Timetable& Timetable::getInstance()
{
  return instance;
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Classroom
/////////////////////////////////////////////////////////////////////////////////////////////////
int Timetable::addClassroom(const string& name, int seatingCapacity)
{
  int id = Schedulable::currentId++;
  classrooms.insert(Classroom(id, name, seatingCapacity));
  return id;
}

void Timetable::displayClassrooms() const
{
  int index = 0;
  for (set<Classroom>::const_iterator it = classrooms.begin(); it != classrooms.end(); it++, index++)
    cout << index << " - " << it->tuple() << endl;
}

Classroom Timetable::findClassroomByIndex(int index) const
{
  if (index < 0 || index >= (int)classrooms.size()) return Classroom();   // indice invalide : objet vide
  set<Classroom>::const_iterator it = classrooms.begin();
  advance(it, index);
  return *it;
}

Classroom Timetable::findClassroomById(int id) const
{
  set<Classroom>::const_iterator it = classrooms.begin();
  while (it != classrooms.end() && it->getId() != id) it++;
  if (it == classrooms.end()) return Classroom();                          // id inconnu : objet vide
  return *it;
}

void Timetable::deleteClassroomByIndex(int index)
{
  if (index < 0 || index >= (int)classrooms.size()) return;
  set<Classroom>::iterator it = classrooms.begin();
  advance(it, index);
  classrooms.erase(it);
}

void Timetable::deleteClassroomById(int id)
{
  set<Classroom>::iterator it = classrooms.begin();
  while (it != classrooms.end() && it->getId() != id) it++;
  if (it != classrooms.end()) classrooms.erase(it);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Professor
/////////////////////////////////////////////////////////////////////////////////////////////////
int Timetable::addProfessor(const string& lastName, const string& firstName)
{
  int id = Schedulable::currentId++;
  professors.insert(Professor(id, lastName, firstName));
  return id;
}

void Timetable::displayProfessors() const
{
  int index = 0;
  for (set<Professor>::const_iterator it = professors.begin(); it != professors.end(); it++, index++)
    cout << index << " - " << it->tuple() << endl;
}

Professor Timetable::findProfessorByIndex(int index) const
{
  if (index < 0 || index >= (int)professors.size()) return Professor();   // indice invalide : objet vide
  set<Professor>::const_iterator it = professors.begin();
  advance(it, index);
  return *it;
}

Professor Timetable::findProfessorById(int id) const
{
  set<Professor>::const_iterator it = professors.begin();
  while (it != professors.end() && it->getId() != id) it++;
  if (it == professors.end()) return Professor();                          // id inconnu : objet vide
  return *it;
}

void Timetable::deleteProfessorByIndex(int index)
{
  if (index < 0 || index >= (int)professors.size()) return;
  set<Professor>::iterator it = professors.begin();
  advance(it, index);
  professors.erase(it);
}

void Timetable::deleteProfessorById(int id)
{
  set<Professor>::iterator it = professors.begin();
  while (it != professors.end() && it->getId() != id) it++;
  if (it != professors.end()) professors.erase(it);
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Group
/////////////////////////////////////////////////////////////////////////////////////////////////
int Timetable::addGroup(const string& name)
{
  int id = Schedulable::currentId++;
  groups.insert(Group(id, name));
  return id;
}

void Timetable::displayGroups() const
{
  int index = 0;
  for (set<Group>::const_iterator it = groups.begin(); it != groups.end(); it++, index++)
    cout << index << " - " << it->tuple() << endl;
}

Group Timetable::findGroupByIndex(int index) const
{
  if (index < 0 || index >= (int)groups.size()) return Group();   // indice invalide : objet vide
  set<Group>::const_iterator it = groups.begin();
  advance(it, index);
  return *it;
}

Group Timetable::findGroupById(int id) const
{
  set<Group>::const_iterator it = groups.begin();
  while (it != groups.end() && it->getId() != id) it++;
  if (it == groups.end()) return Group();                          // id inconnu : objet vide
  return *it;
}

void Timetable::deleteGroupByIndex(int index)
{
  if (index < 0 || index >= (int)groups.size()) return;
  set<Group>::iterator it = groups.begin();
  advance(it, index);
  groups.erase(it);
}

void Timetable::deleteGroupById(int id)
{
  set<Group>::iterator it = groups.begin();
  while (it != groups.end() && it->getId() != id) it++;
  if (it != groups.end()) groups.erase(it);
}
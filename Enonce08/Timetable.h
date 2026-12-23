#ifndef TIMETABLE_H
#define TIMETABLE_H

#include <set>
#include <string>
#include "Classroom.h"
#include "Professor.h"
#include "Group.h"

class Timetable
{
private:
  std::set<Classroom> classrooms;
  std::set<Professor> professors;
  std::set<Group>     groups;

  static Timetable instance;

  Timetable();
  Timetable(const Timetable&) = delete;
  Timetable& operator=(const Timetable&) = delete;

public:
  static Timetable& getInstance();

  ~Timetable();

  int addClassroom(const std::string& name, int seatingCapacity);
  void displayClassrooms() const;
  Classroom findClassroomByIndex(int index) const;
  Classroom findClassroomById(int id) const;
  void deleteClassroomByIndex(int index);
  void deleteClassroomById(int id);

  int addProfessor(const std::string& lastName, const std::string& firstName);
  void displayProfessors() const;
  Professor findProfessorByIndex(int index) const;
  Professor findProfessorById(int id) const;
  void deleteProfessorByIndex(int index);
  void deleteProfessorById(int id);

  int addGroup(const std::string& name);
  void displayGroups() const;
  Group findGroupByIndex(int index) const;
  Group findGroupById(int id) const;
  void deleteGroupByIndex(int index);
  void deleteGroupById(int id);
};

#endif

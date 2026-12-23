Test8b: Test8b.o Timetable.o Classroom.o Professor.o Group.o Schedulable.o
	g++ -o Test8b Test8b.o Timetable.o Classroom.o Professor.o Group.o Schedulable.o

Schedulable.o: Schedulable.cpp Schedulable.h
	g++ -c Schedulable.cpp -o Schedulable.o

Classroom.o: Classroom.cpp Classroom.h Schedulable.h
	g++ -c Classroom.cpp -o Classroom.o

Professor.o: Professor.cpp Professor.h Schedulable.h
	g++ -c Professor.cpp -o Professor.o

Group.o: Group.cpp Group.h Schedulable.h
	g++ -c Group.cpp -o Group.o

Timetable.o: Timetable.cpp Timetable.h Classroom.h Professor.h Group.h Schedulable.h
	g++ -c Timetable.cpp -o Timetable.o

Test8b.o: Test8b.cpp Timetable.h Classroom.h Professor.h Group.h Schedulable.h
	g++ -c Test8b.cpp -o Test8b.o

clean:
	rm -f Test8b.o Timetable.o Classroom.o Professor.o Group.o Schedulable.o Test8b
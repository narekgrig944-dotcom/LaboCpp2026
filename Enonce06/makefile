Test6: Test6.o Time.o Timing.o Event.o Classroom.o Schedulable.o Exception.o TimeException.o TimingException.o
	g++ -o Test6 Test6.o Time.o Timing.o Event.o Classroom.o Schedulable.o Exception.o TimeException.o TimingException.o

Exception.o: Exception.cpp Exception.h
	g++ -c Exception.cpp -o Exception.o

TimeException.o: TimeException.cpp TimeException.h Exception.h
	g++ -c TimeException.cpp -o TimeException.o

TimingException.o: TimingException.cpp TimingException.h Exception.h
	g++ -c TimingException.cpp -o TimingException.o

Schedulable.o: Schedulable.cpp Schedulable.h
	g++ -c Schedulable.cpp -o Schedulable.o

Classroom.o: Classroom.cpp Classroom.h Schedulable.h
	g++ -c Classroom.cpp -o Classroom.o

Time.o: Time.cpp Time.h TimeException.h Exception.h
	g++ -c Time.cpp -o Time.o

Timing.o: Timing.cpp Timing.h Time.h TimingException.h Exception.h
	g++ -c Timing.cpp -o Timing.o

Event.o: Event.cpp Event.h Timing.h Time.h TimingException.h Exception.h
	g++ -c Event.cpp -o Event.o

Test6.o: Test6.cpp Time.h Timing.h Event.h Classroom.h Schedulable.h
	g++ -c Test6.cpp -o Test6.o

clean:
	rm -f Exception.o TimeException.o TimingException.o Schedulable.o Classroom.o Time.o Timing.o Event.o Test6.o Test6

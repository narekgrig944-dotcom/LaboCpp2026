Test7: Test7.o Time.o Timing.o Event.o Classroom.o Schedulable.o Exception.o TimeException.o TimingException.o XmlFileSerializerException.o
	g++ -o Test7 Test7.o Time.o Timing.o Event.o Classroom.o Schedulable.o Exception.o TimeException.o TimingException.o XmlFileSerializerException.o

Exception.o: Exception.cpp Exception.h
	g++ -c Exception.cpp -o Exception.o

TimeException.o: TimeException.cpp TimeException.h Exception.h
	g++ -c TimeException.cpp -o TimeException.o

TimingException.o: TimingException.cpp TimingException.h Exception.h
	g++ -c TimingException.cpp -o TimingException.o

XmlFileSerializerException.o: XmlFileSerializerException.cpp XmlFileSerializerException.h Exception.h
	g++ -c XmlFileSerializerException.cpp -o XmlFileSerializerException.o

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

Test7.o: Test7.cpp Time.h Timing.h Event.h Classroom.h Schedulable.h XmlFileSerializer.hpp XmlFileSerializerException.h Exception.h
	g++ -c Test7.cpp -o Test7.o

clean:
	rm -f Exception.o TimeException.o TimingException.o XmlFileSerializerException.o Schedulable.o Classroom.o Time.o Timing.o Event.o Test7.o Test7
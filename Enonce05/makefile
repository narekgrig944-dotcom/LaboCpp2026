Test5: Test5.o Time.o Timing.o Event.o Exception.o TimeException.o TimingException.o
	g++ -o Test5 Test5.o Time.o Timing.o Event.o Exception.o TimeException.o TimingException.o

Exception.o: Exception.cpp Exception.h
	g++ -c Exception.cpp -o Exception.o

TimeException.o: TimeException.cpp TimeException.h Exception.h
	g++ -c TimeException.cpp -o TimeException.o

TimingException.o: TimingException.cpp TimingException.h Exception.h
	g++ -c TimingException.cpp -o TimingException.o

Time.o: Time.cpp Time.h TimeException.h Exception.h
	g++ -c Time.cpp -o Time.o

Timing.o: Timing.cpp Timing.h Time.h TimingException.h Exception.h
	g++ -c Timing.cpp -o Timing.o

Event.o: Event.cpp Event.h Timing.h Time.h TimingException.h Exception.h
	g++ -c Event.cpp -o Event.o

Test5.o: Test5.cpp Time.h Timing.h Event.h TimeException.h TimingException.h Exception.h
	g++ -c Test5.cpp -o Test5.o

clean:
	rm -f Exception.o TimeException.o TimingException.o Time.o Timing.o Event.o Test5.o Test5

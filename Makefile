CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -I$(shell pg_config --includedir)
LDLIBS = -L$(shell pg_config --libdir) -lpq

main: main.o Database.o Input.o Queries.o
	$(CXX) main.o Database.o Input.o Queries.o -o main $(LDLIBS)

main.o: main.cpp Database.h Input.h Queries.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Database.o: Database.cpp Database.h
	$(CXX) $(CXXFLAGS) -c Database.cpp

Input.o: Input.cpp Input.h
	$(CXX) $(CXXFLAGS) -c Input.cpp

Queries.o: Queries.cpp Queries.h Database.h Input.h
	$(CXX) $(CXXFLAGS) -c Queries.cpp

clean:
	rm -f main *.o

.PHONY: clean

CXX = g++
CXXFLAGS = -std=c++20 -g -O0 -Wall -Wextra
LDLIBS = -lgtest_main -lgtest -pthread

.PHONY: all run test debug test-debug clean

all: solution tests

solution: solution.cpp functions.cpp functions.h
	$(CXX) $(CXXFLAGS) solution.cpp functions.cpp -o solution

tests: tests.cpp functions.cpp functions.h
	$(CXX) $(CXXFLAGS) tests.cpp functions.cpp -o tests $(LDLIBS)

run: solution
	./solution

test: tests
	./tests

debug: solution
	gdb ./solution

test-debug: tests
	gdb ./tests

clean:
	rm -f solution tests

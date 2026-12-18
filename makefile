CXX ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

.PHONY: all run test sanitize leakcheck clean

all: queens

queens: main.o Solver.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test_solver: tests/test_solver.o Solver.o
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp Solver.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: queens
	./queens

test: test_solver
	./test_solver

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_solver.cpp Solver.cpp -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_solver
	valgrind --leak-check=full --error-exitcode=1 ./test_solver

clean:
	rm -f *.o tests/*.o queens test_solver test_sanitize

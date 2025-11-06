CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: calc

calc: calc.cpp
	$(CXX) $(CXXFLAGS) calc.cpp -o calc

clean:
	rm -f calc


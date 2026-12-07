CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -O2
SRC = $(wildcard src/*.cpp)

merklerex: $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o merklerex

clean:
	rm -f merklerex

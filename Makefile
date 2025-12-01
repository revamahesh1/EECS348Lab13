CXX = g++
CXXFLAGS = -std=c++17 -Wall

all: lab13

lab13: lab13.cpp
	$(CXX) $(CXXFLAGS) lab13.cpp -o lab13

clean:
	rm -f lab13

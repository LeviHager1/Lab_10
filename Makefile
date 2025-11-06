CXX = g++
CXXFLAGS = -std=c++17 -Wall

all: main

main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

clean:
	rm -f main

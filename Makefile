CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O3 -Wall -Wextra -Wno-unused-parameter
LDFLAGS  ?= -pthread

raytracer: src/*.cpp src/*.h
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp $(LDFLAGS)

clean:
	rm -f raytracer

.PHONY: clean

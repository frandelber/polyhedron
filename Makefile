CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
LDFLAGS := -lglfw -lGLEW -lGL

TARGETS := polyhedron.out 2polyhedron.out

.PHONY: all run run2 clean

all: $(TARGETS)

%.out: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

run: polyhedron.out
	./polyhedron.out

run2: 2polyhedron.out
	./2polyhedron.out

clean:
	rm -f $(TARGETS)

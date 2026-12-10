CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

.PHONY: all p1 p2 p3 teoria clean

all: p1 p2 p3 teoria

p1: p1_lineales

p2: p2_arboles

p3: p3_grafos

teoria: p4_teoria

p1_lineales: p1_lineales.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

p2_arboles: p2_arboles.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

p3_grafos: p3_grafos.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

p4_teoria: p4_teoria.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f p1_lineales p2_arboles p3_grafos p4_teoria

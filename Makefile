CXXFLAGS=-O3 -mavx2 -mfma -fopenmp -std=c++20 -Wall -Wextra
all: search render check patch examples
%: src/%.cpp src/optics.hpp
	$(CXX) $(CXXFLAGS) $< -o $@
render examples: %: src/%.cpp src/optics.hpp src/studio.hpp
	$(CXX) $(CXXFLAGS) $< -lwebp -o $@
patch: src/search.cpp

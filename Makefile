CXXFLAGS=-O3 -mavx2 -mfma -fopenmp -std=c++20 -Wall -Wextra
all: search render check patch
%: src/%.cpp src/optics.hpp
	$(CXX) $(CXXFLAGS) $< -o $@
render: src/render.cpp src/optics.hpp
	$(CXX) $(CXXFLAGS) $< -lwebp -o $@
patch: src/search.cpp

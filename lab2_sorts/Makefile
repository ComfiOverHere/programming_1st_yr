CXX = g++
CXXFLAGS = -std=c++20 -pedantic -Wall -Werror -Iinclude

lab2_sorts: src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o lab2_sorts

lab2_sorts_tests: src/test.cpp
	$(CXX) $(CXXFLAGS) src/test.cpp -o lab2_sorts_tests

obj:
	mkdir -p obj

clean:
	rm -f lab2_sorts lab2_sorts_tests obj/lab2_sorts
	rm -fr obj

.PHONY: clean
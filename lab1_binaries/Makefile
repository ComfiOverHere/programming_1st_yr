CXX = g++
CXXFLAGS = -std=c++20 -pedantic -Wall -Werror -Iinclude

lab1_binaries: src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o lab1_binaries

obj:
	mkdir -p obj

clean:
	rm -f lab1_binaries obj/lab1_binaries
	rm -fr obj

.PHONY: clean
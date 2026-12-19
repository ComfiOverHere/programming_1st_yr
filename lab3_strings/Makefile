CXX = g++
CXXFLAGS = -std=c++20 -pedantic -Wall -Werror -Iinclude

lab3_strings: src/main.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o lab3_strings

obj:
	mkdir -p obj

clean:
	rm -f lab3_strings obj/lab3_strings
	rm -fr obj

.PHONY: clean
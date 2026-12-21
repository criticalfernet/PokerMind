CXX = g++
CXXFLAGS = -O3 -march=native -std=c++23 -Wall -Wextra -g -MMD -MP -IsourceFiles


SOURCES := $(shell find sourceFiles -type f -name '*.cpp')
OBJECTS := $(patsubst sourceFiles/%.cpp,build/%.o,$(SOURCES))

TARGET = build/game


build/%.o: sourceFiles/%.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@


run: $(TARGET)
	@./$(TARGET)

clean: 
	rm -r build

.PHONY: run clean
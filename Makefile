# Makefile for Marble Kingdoms Game

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = marble_kingdoms
SOURCES = main.cpp Game.cpp Map.cpp Kingdom.cpp Cell.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

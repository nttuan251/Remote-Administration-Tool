# Makefile for Remote Administration Tool - Client
# Compiler: g++ (MinGW for Windows)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
LDFLAGS = -lws2_32

TARGET = client.exe
SOURCES = main.cpp client.cpp ui_helper.cpp feature_handler.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q *.o $(TARGET) screenshot_*.bmp 2>nul

run: $(TARGET)
	$(TARGET)

.PHONY: all clean run

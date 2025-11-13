# Makefile for Remote Administration Tool - Server
# Compiler: g++ (MinGW for Windows)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
LDFLAGS = -lws2_32 -lgdi32

TARGET = server.exe
SOURCES = main.cpp server.cpp keylogger.cpp process_manager.cpp registry_manager.cpp screenshot.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q *.o $(TARGET) fileKeyLog.txt fileReg.reg 2>nul

run: $(TARGET)
	$(TARGET)

.PHONY: all clean run

CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17
LDFLAGS = -lz3

TARGET = 7b.exe
SOURCE = 7b.cpp

all:
	$(CXX) $(SOURCE) $(CXXFLAGS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean

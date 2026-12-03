CXX = g++
CXXFLAGS = -Wall -O2
TARGET = echo

all: $(TARGET)

$(TARGET): echo.cpp
 $(CXX) $(CXXFLAGS) -o $@ $^

clean:
 rm -f $(TARGET)

.PHONY: all clean

CXX = g++
CXXFLAGS = -Wall -O2
TARGET = daytime

all: $(TARGET)

$(TARGET): daytime.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

.PHONY: all clean

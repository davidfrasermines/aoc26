CXX = g++
CXXFLAGS = -std=c++20 -g -O0 -Wall -Wextra
TARGET = solution2

.PHONY: all run debug clean

all: $(TARGET)

#$(TARGET): solution2.cpp
#	$(CXX) $(CXXFLAGS) solution2.cpp -o $(TARGET) 2>errorlog

$(TARGET): solution2.cpp
	$(CXX) $(CXXFLAGS) solution2.cpp -o $(TARGET) 

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -f $(TARGET)

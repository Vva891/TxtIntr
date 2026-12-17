CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LDFLAGS = -lm
TARGET = calculator
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o

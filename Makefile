CXX = g++
CXXFLAGS = -Wall -O2
LIBS = -lsfml-graphics -lsfml-window -lsfml-system
TARGET = sfml-app
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) main.o

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -O2
TARGET = lab3
OBJS = main.o task1/task1.o task2/task2.o task3/task3.o task4/task4.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

task1/task1.o: task1/task1.cpp
	$(CXX) $(CXXFLAGS) -c task1/task1.cpp -o task1/task1.o

task2/task2.o: task2/task2.cpp
	$(CXX) $(CXXFLAGS) -c task2/task2.cpp -o task2/task2.o

task3/task3.o: task3/task3.cpp
	$(CXX) $(CXXFLAGS) -c task3/task3.cpp -o task3/task3.o

task4/task4.o: task4/task4.cpp
	$(CXX) $(CXXFLAGS) -c task4/task4.cpp -o task4/task4.o

clean:
	rm -f main.o $(TARGET)
	rm -f task1/*.o task2/*.o task3/*.o task4/*.o

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
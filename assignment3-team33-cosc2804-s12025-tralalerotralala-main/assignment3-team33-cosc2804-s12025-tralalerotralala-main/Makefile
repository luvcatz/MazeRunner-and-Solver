.default: all

all: mazeRunner

clean:
	rm -f mazeRunner *.o

mazeRunner: mazeRunner.o MazeBuilder.o MazeRandomGenerator.o MazeReader.o MazeSolver.o MazeValidator.o MenuUtils.o TerrainLinkedList.o TerrainNode.o
	g++ -Wall -Werror -std=c++17 -g -O -o $@ $^ -lmcpp

%.o: %.cpp
	g++ -Wall -Werror -std=c++17 -g -O -c $^
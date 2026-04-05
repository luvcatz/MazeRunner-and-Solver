#ifndef MAZE_RANDOM_GENERATOR_H
#define MAZE_RANDOM_GENERATOR_H

#include "mcpp/mcpp.h"
#include <vector>
#include <queue>
#include <utility>
#include <random>
#include <ctime> 

// This class holds the functions required for Task 2 (Generating Random Maze).

class MazeRandomGenerator {
    public:
        void recursiveDivisionTesting(std::vector<std::vector<char>>& maze, int x1, int y1, int x2, int y2, bool lastDivisionHorizontal);
        void recursiveDivision(std::vector<std::vector<char>>& maze, int x1, int y1, int x2, int y2, std::mt19937& rng, bool testingMode, bool lastDivisionHorizontal);
        bool hasPath(const std::vector<std::vector<char>>& maze, std::pair<int, int> start, std::pair<int, int> end);
        void ensurePathExists(std::vector<std::vector<char>>& maze, std::pair<int, int> entry, std::pair<int, int> exit);
        void ensureMinimalPath(std::vector<std::vector<char>>& maze, std::pair<int, int> entry, std::pair<int, int> exit);
        void addRandomObstacles(std::vector<std::vector<char>>& maze, std::mt19937& rng);
        void generateRandomMaze(std::vector<std::vector<char>>& maze, unsigned int width, unsigned int height, bool testingMode);
};

#endif
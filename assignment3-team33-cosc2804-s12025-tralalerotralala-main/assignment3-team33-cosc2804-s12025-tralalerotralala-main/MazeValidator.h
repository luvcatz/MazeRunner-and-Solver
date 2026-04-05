#ifndef MAZE_VALIDATOR_H
#define MAZE_VALIDATOR_H

#include <vector>
#include <queue>
#include <utility> 
#include <iostream> 

// This class holds the functions for input validation in Task 1.

class MazeValidator {
    public:
        bool invalidEntrance(std::vector< std::vector<char> >& maze, int& entrancesFound);
        void fixEntrance(std::vector< std::vector<char> >& maze, int entrancesFound);
        bool checkIsolation(std::vector< std::vector<char> >& maze, std::pair<int, int> entrance, std::vector<std::vector<bool>>& visitedPath);
        bool fixIsolation(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>> visitedPath);
        bool checkLoop(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>>& visitedWalls);
        bool fixLoop(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>> visitedWalls);
};

#endif
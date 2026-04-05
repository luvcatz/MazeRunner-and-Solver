#ifndef MAZE_SOLVER_H
#define MAZE_SOLVER_H

#include <vector>       
#include <utility>      
#include <cstdlib>      
#include <queue>        
#include <set>          
#include <map>          
#include <deque>        
#include <iostream>     
#include <thread>       
#include <chrono>       
#include "mcpp/mcpp.h"
#include "MazeBuilder.h"

// This class holds the functions required for Task 3 (Solving Maze).

class MazeSolver {
    public:
        void solvingManually(std::vector<std::vector<char>>& maze, mcpp::Coordinate basePoint, bool testingMode);
        void escapeRouteFunction();
    private:
        bool isAtExit(const mcpp::Coordinate& currentCoordinate);
};

#endif
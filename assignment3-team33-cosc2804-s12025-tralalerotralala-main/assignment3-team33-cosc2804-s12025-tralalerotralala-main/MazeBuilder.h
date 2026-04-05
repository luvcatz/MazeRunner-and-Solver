#ifndef MAZE_BUILDER_H
#define MAZE_BUILDER_H

#include <vector>               
#include <utility>              
#include <iostream>     
#include <chrono>
#include <thread>        
#include "mcpp/mcpp.h"          
#include "TerrainLinkedList.h"  
#include "TerrainNode.h"        

// This class holds the functions for building the maze, flattening and restoring the terrain in Task 1.

class MazeBuilder {
    public:
        void buildMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& coords, TerrainLinkedList& mazeNode);
        std::pair<int, int> findEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint);
        void markEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint);
        void removeEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate basePoint);
        void removeMaze(const TerrainLinkedList& mazeNode);
        void flattenTerrain(mcpp::Coordinate& basePoint, std::vector< std::vector<char> >& maze, TerrainLinkedList& node);
        void restoreTerrain(const TerrainLinkedList& node, mcpp::Coordinate& basePoint);
        void someDelay(void);
        void oneSecDelay(void);
};

#endif
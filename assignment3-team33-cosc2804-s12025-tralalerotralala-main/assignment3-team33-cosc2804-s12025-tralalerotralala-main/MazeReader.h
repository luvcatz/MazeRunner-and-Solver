#ifndef MAZE_READER_H
#define MAZE_READER_H

#include "mcpp/mcpp.h"
#include <iostream>
#include "MazeBuilder.h"
#include "MazeValidator.h"

class MazeReader {
    public:
        bool readBasePoint(mcpp::Coordinate& start, int mode);
        bool readLengthWidth(unsigned int& xlength, unsigned int& zlength);
        bool readMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& basePoint, int mode);
        void printMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& coords);
};

#endif
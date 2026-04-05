#include "MazeBuilder.h"

void MazeBuilder::buildMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& coords, TerrainLinkedList& mazeNode){
    mcpp::MinecraftConnection mc;
    std::cout << "**Building Maze Structure**" << std::endl;
    for (unsigned int z = 0; z < maze.size(); z++){
        for (unsigned int x = 0; x < maze[0].size(); x++){
            if(maze[z][x] == 'x'){  
                for (double y = 0; y < 3; y++){
                    mc.setBlock(coords + mcpp::Coordinate(x, y, z), mcpp::Blocks::ACACIA_WOOD_PLANK);
                    mazeNode.Prepend(coords + mcpp::Coordinate(x, y, z), mcpp::Blocks::AIR);
                    someDelay();
                }
            }
        }
    }
    markEntrance(maze, coords);
    std::cout << "**End Building Maze**" << std::endl;
    std::cout << std::endl;
}

//returns coordinates to entrance
std::pair<int, int> MazeBuilder::findEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    int zlength = maze.size();
    int xlength = maze[0].size();

    std::pair<int, int> isEntrance = { -1, -1 }; 
    mcpp::Coordinate currentCoordinate;

    for (int z = 0; z < zlength; z++) {
        for (int x = 0; x < xlength; x++) {
            if (maze[z][x] == '.' && (z == 0 || z == zlength - 1 || x == 0 || x == xlength - 1)) {

                if (z == 0 && z + 1 < zlength && maze[z + 1][x] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z - 1 };
                    isEntrance = { z, x };
                }

                if (z == zlength - 1 && z - 1 >= 0 && maze[z - 1][x] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z + 1 };
                    isEntrance = { z, x };
                }

                if (x == 0 && x + 1 < xlength && maze[z][x + 1] == '.') {
                    currentCoordinate = { basePoint.x + x - 1, basePoint.y, basePoint.z + z };
                    isEntrance = { z, x };
                }

                if (x == xlength - 1 && x - 1 >= 0 && maze[z][x - 1] == '.') {
                    currentCoordinate = { basePoint.x + x + 1, basePoint.y, basePoint.z + z };
                    isEntrance = { z, x };
                }
            }
        }
    }
    return isEntrance;
}

void MazeBuilder::markEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    int zlength = maze.size();
    int xlength = maze[0].size();

    // stores the coordinates of the entrance once found
    std::pair<int, int> isEntrance = { -1, -1 }; 
    mcpp::Coordinate currentCoordinate;

    for (int z = 0; z < zlength; z++) {
        for (int x = 0; x < xlength; x++) {
            if (maze[z][x] == '.' && (z == 0 || z == zlength - 1 || x == 0 || x == xlength - 1)) {

                if (z == 0 && z + 1 < zlength && maze[z + 1][x] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z};
                    isEntrance = { z, x };
                }

                if (z == zlength - 1 && z - 1 >= 0 && maze[z - 1][x] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z};
                    isEntrance = { z, x };
                }

                if (x == 0 && x + 1 < xlength && maze[z][x + 1] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z };
                    isEntrance = { z, x };
                }

                if (x == xlength - 1 && x - 1 >= 0 && maze[z][x - 1] == '.') {
                    currentCoordinate = { basePoint.x + x, basePoint.y, basePoint.z + z };
                    isEntrance = { z, x };
                }
            }
        }
    }
    if (isEntrance.first != -1) {
        mc.setBlock(currentCoordinate, mcpp::Blocks::BLUE_CARPET);
    }
}

void MazeBuilder::removeEntrance(std::vector<std::vector<char>>& maze, mcpp::Coordinate basePoint) {
    std::pair<int, int> entrance = findEntrance(maze, basePoint);
    mcpp::MinecraftConnection mc;
    mc.setBlock({basePoint.x + entrance.second, basePoint.y, basePoint.z + entrance.first}, mcpp::Blocks::AIR);
}

void MazeBuilder::removeMaze(const TerrainLinkedList& mazeNode) {
    mcpp::MinecraftConnection mc;
    TerrainNode* currNode = mazeNode.GetHead();
    while (currNode != nullptr) {
        mcpp::Coordinate coord = currNode->GetCoord();
        mcpp::BlockType blockID = currNode->GetBlock();
        
        mc.setBlock(coord, blockID);
        someDelay();

        currNode = currNode->GetNext();
    }
}

//flattening the terrain
void MazeBuilder::flattenTerrain(mcpp::Coordinate& basePoint, std::vector< std::vector<char> >& maze, TerrainLinkedList& node){
    mcpp::MinecraftConnection mc;

    int zlength = maze.size();
    int xlength = maze[0].size();
    int playerHeight = basePoint.y - 1;

    for (int z = basePoint.z - 1; z <= basePoint.z + zlength; z++){
        for (int x = basePoint.x - 1; x <= basePoint.x + xlength ; x++){

            // blocks above player
            int currHeight = mc.getHeight(x, z);
            //for (int i = 1; i <= 5; i++){ // (doesn't work for trees)
            int heightAbove = currHeight - playerHeight;
            for (int i = 1; i <= heightAbove; i++){
                mcpp::Coordinate coordAboveGround(x, playerHeight + i, z);
                mcpp::BlockType blockID = mc.getBlock(coordAboveGround);
                mc.setBlock(coordAboveGround, mcpp::Blocks::AIR);
                node.Prepend(coordAboveGround, blockID);
            }

            // blocks below player
            for (int y = mc.getHeight(x,z); y < playerHeight; ++y){
                mcpp::Coordinate coordBelowGround(x, y, z);
                mcpp::BlockType blockID = mc.getBlock(coordBelowGround);
                mcpp::Coordinate newCoord(x, y + 1, z);
                mc.setBlock(newCoord, blockID);
                node.Prepend(newCoord, blockID);
            }
        }
    }
}

void MazeBuilder::restoreTerrain(const TerrainLinkedList& node, mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    TerrainNode* currNode = node.GetHead();
    while (currNode != nullptr) {
        mcpp::Coordinate coord = currNode->GetCoord();
        mcpp::BlockType blockID = currNode->GetBlock();
        
        int currHeight = coord.y;
        int playerHeight = basePoint.y - 1;
        if (currHeight > playerHeight) {
            mc.setBlock(coord, blockID);
            someDelay();
        }
        else if (currHeight <= playerHeight) {
            mc.setBlock(coord, mcpp::Blocks::AIR);
            someDelay();
        }
        currNode = currNode->GetNext();
    }
}

namespace mcpp {
    inline bool operator<(const mcpp::Coordinate &a, const mcpp::Coordinate &b) noexcept {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        return a.z < b.z;
    }
}

// 50 milisecond delay
void MazeBuilder::someDelay(void){
    std::this_thread::sleep_for(std::chrono::milliseconds(50) );
}

// 1 second delay
void MazeBuilder::oneSecDelay(void) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
}
#include "MazeSolver.h"

//solving the maze manually function
void MazeSolver::solvingManually(std::vector<std::vector<char>>& maze, mcpp::Coordinate basePoint, bool testingMode) {
    mcpp::MinecraftConnection mc;
    //zlength = number of rows, xlength = number of columns
    unsigned int zlength = maze.size(); 
    unsigned int xlength = maze[0].size();
    //constant y value above the ground
    int y = basePoint.y; 

    //stores only air blocks
    std::vector<std::pair<int,int>> noBlocks; 

    for (unsigned int z = 0; z < zlength; ++z){
        for (unsigned int x = 0; x < xlength; ++x){
            mcpp::Coordinate coord(basePoint.x + x, y, basePoint.z + z);
            mcpp::BlockType blockID = mc.getBlock(coord);

            if (blockID == mcpp::Blocks::AIR){
                noBlocks.push_back({x,z});  
            }
        }
    }

    //stores x value where player needs to be placed
    int randomX = -1; 
    //stores z value where player needs to be placed
    int randomZ = -1; 

    if (testingMode) {
        //checks maximum distance from the base point
        int maxDistance = -1; 
        // loop to see which has the largest value
        for (const auto& farthestBlock : noBlocks) { 
            // x and z value of the farthest air block using manhattan distance
            int farthestDistance = farthestBlock.first + farthestBlock.second; 
            if (farthestDistance > maxDistance) {
                maxDistance = farthestDistance; 
                randomX = farthestBlock.first;
                randomZ = farthestBlock.second;
            }
        }
    } else {
        if (!noBlocks.empty()) {
            //random function to pick random value for x and z
            int i = rand() % noBlocks.size(); 
            randomX = noBlocks[i].first;
            randomZ = noBlocks[i].second;
        }
        
    }

    // set the player to the random value
    if (randomX != -1 && randomZ != -1) {
        mcpp::Coordinate setPlayer(basePoint.x + randomX, y + 1, basePoint.z + randomZ);
        mc.setPlayerPosition(setPlayer);
    }

}

//coordinate to compare as the STL container is not supported by map and set
struct CoordinateComparator { 
    bool operator()(const mcpp::Coordinate& a, const mcpp::Coordinate& b) const {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        return a.z < b.z;
    }
};

//checks if the exit is being reached which is blue carpet block
bool MazeSolver::isAtExit(const mcpp::Coordinate& currentCoordinate) { 
    mcpp::MinecraftConnection mc;
    mcpp::Coordinate isBlueCarpet = currentCoordinate;
    return mc.getBlock(isBlueCarpet) == mcpp::Blocks::BLUE_CARPET;
}

//function to show the escape route
void MazeSolver::escapeRouteFunction() {
    std::cout << "Escape Route Running" << std::endl;
    mcpp::MinecraftConnection mc;
    mcpp::Coordinate basePoint; 

    //blocks that need to be explored
    std::queue<mcpp::Coordinate> toCheck; 
    //blocks thare already been explored
    std::set<mcpp::Coordinate, CoordinateComparator> checked; 
    //map to path been already explored
    std::map<mcpp::Coordinate, mcpp::Coordinate, CoordinateComparator> previous; 

    std::vector<mcpp::Coordinate> directions = {
        //east (+x)
        {1, 0, 0},
        //west (-x) 
        {-1, 0, 0}, 
        //south (+z)
        {0, 0, 1}, 
        //north (-z)
        {0, 0, -1} 
    };

    // store the initial coordinates
    basePoint = mc.getPlayerPosition();
    // the player position being pushed 
    toCheck.push(basePoint);
    // the player position been checked 
    checked.insert(basePoint); 

    mcpp::Coordinate mazeExit;
    bool exitFound = false;

    //BFS algorithm
    // this checks the current coordinate in queue and remove it from the queue
    while (!toCheck.empty() && !exitFound) {
        mcpp::Coordinate currentCoordinate = toCheck.front();
        toCheck.pop();

        // this checks if the current coordinate is an exit(blue carpet)
        if (isAtExit(currentCoordinate)) { 
            mazeExit = currentCoordinate;
            exitFound = true;
        } else {
            //this explores all directions of the current coordinate and goes where there is a way to go
            for (const auto& direction : directions) { 
                mcpp::Coordinate nextBlock = {
                    currentCoordinate.x + direction.x,
                    currentCoordinate.y,
                    currentCoordinate.z + direction.z
                };
                // next coordinate
                mcpp::BlockType blockID = mc.getBlock(nextBlock); 
                // skips if a wall
                if ((!checked.count(nextBlock)) && (blockID != mcpp::Blocks::ACACIA_WOOD_PLANK)) { 
                    // push the checked blocks in the queue
                    toCheck.push(nextBlock); 
                    checked.insert(nextBlock);
                    // stores the path
                    previous[nextBlock] = currentCoordinate; 
                }
            }
        }
    }

    // if there is no exit found then the prompt is called
    if (!exitFound) { 
        mc.postToChat("Sorry, no path, you are trapped!");
        return;
    }

    // deque being used to store the previous mapping like the start and the exit, its ilke reversing the path.
    std::deque<mcpp::Coordinate> path; 
    for (mcpp::Coordinate pathStep = mazeExit; pathStep != basePoint; pathStep = previous[pathStep]) {
        path.push_front(pathStep);
    }

    //index for step
    int i = 1; 
    // this loop places the lime carpet to show the direction and removes the lime carpet after one sec by air block
    for (const auto& step : path) { 
        int groundY = mc.getHeight(step.x, step.z);
        mcpp::Coordinate top = {step.x, groundY + 1, step.z};
        std::cout << "Step[" << i << "]: (" << step.x << ", " << groundY + 1 << ", " << step.z << ")" << std::endl;
        if (mc.getBlock(top) != mcpp::Blocks::BLUE_CARPET) {
            mc.setBlock(top, mcpp::Blocks::LIME_CARPET);
            MazeBuilder builder;
            builder.oneSecDelay();
            mc.setBlock(top, mcpp::Blocks::AIR);
            ++i;
        }
    }
}

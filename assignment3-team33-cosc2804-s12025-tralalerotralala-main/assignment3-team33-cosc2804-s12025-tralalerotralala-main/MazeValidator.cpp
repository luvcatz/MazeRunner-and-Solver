#include "MazeValidator.h"

// input validation: ensure the maze only contains one entrance.
bool MazeValidator::invalidEntrance(std::vector< std::vector<char> >& maze, int& entrancesFound) {
    unsigned int zlength = maze.size();
    unsigned int xlength = maze[0].size();
    bool badEntrance = false;
    for (unsigned int z = 0; z < zlength; z++){
        for (unsigned int x = 0; x < xlength; x++){
            if (maze[z][x] == '.' && (z == 0 || z == zlength - 1 || x == 0 || x == xlength - 1)) {
                entrancesFound++;
            }
        }
    }
    if (entrancesFound != 1) {
        badEntrance = true;
    }
    return badEntrance;
}

void MazeValidator::fixEntrance(std::vector< std::vector<char> >& maze, int entrancesFound) {
    unsigned int zlength = maze.size();
    unsigned int xlength = maze[0].size();
    if (entrancesFound < 1) {
        bool entrancePlaced = false;
        for (unsigned int x = 1; x < xlength - 1; x++){
            //  if the 2nd row has a potential opening, open up above it
            if (maze[1][x] == '.') { 
                if (!entrancePlaced) {
                    maze[0][x] = '.';
                    std::cout << "Placing entrance" << std::endl;
                    entrancePlaced = true;
                }
            }
        }
    }
    else if (entrancesFound > 1) {
        bool oneEntrance = false;
        for (unsigned int z = 0; z < zlength; z++){
            for (unsigned int x = 0; x < xlength; x++){
                if (maze[z][x] == '.' && (z == 0 || z == zlength - 1 || x == 0 || x == xlength - 1)) {
                    if (oneEntrance) {
                        // if entrance already found, make all other entrances 'x'
                        maze[z][x] = 'x';    
                        std::cout << "Removing entrance" << std::endl;
                    }
                    oneEntrance = true;
                }
            }
        }
    }
}

//input validation: fixing isolation
bool MazeValidator::checkIsolation(std::vector< std::vector<char> >& maze, std::pair<int, int> entrance, std::vector<std::vector<bool>>& visitedPath) {
    size_t row = maze.size();
    size_t col = maze[0].size();
    bool isolationDetected = false;

    // if no entrance present, considered isolated
    if (entrance.first < 0 || entrance.second < 0) {
        isolationDetected = true;
    }
    else {
        std::vector<std::pair<int,int>> orientation = {{0,1},{0,-1},{1,0},{-1,0}};

        // counting total number of paths
        int total_paths = 0;
        for (size_t i = 0; i < row; i++) {
            for (size_t j = 0; j < col; j++) {
                if (maze[i][j] == '.') {
                    total_paths++;
                }
            }
        }

        std::queue<std::pair<int,int>> q;
        int total_traversible_paths = 0;

        // counting total number of traversible paths
        q.push(entrance);
        visitedPath[entrance.first][entrance.second] = true;
        total_traversible_paths++;

        while (!q.empty()) {
            std::pair<int, int> current = q.front();
            q.pop();

            for (size_t i = 0; i < orientation.size(); i++) {
                
                // get top, bottom, right, left for each element
                int temp_x = current.first + orientation[i].first;
                int temp_y = current.second + orientation[i].second;

                // validation to avoid out of bounds
                bool inBounds = (temp_x >= 0 && temp_x < static_cast<int>(row) &&
                                temp_y >= 0 && temp_y < static_cast<int>(col));
                if (inBounds) {
                    if (maze[temp_x][temp_y] == '.' && !visitedPath[temp_x][temp_y]) {
                        // if top/bottom/right/left is an unvisited path, put in queue
                        q.push({temp_x, temp_y});
                        visitedPath[temp_x][temp_y] = true;
                        total_traversible_paths++;
                    }
                }
            }
        }
        // if total traversible paths is less than total paths, isolation is detected
        if (total_traversible_paths < total_paths) {
            isolationDetected = true;
        }
    }
    return isolationDetected;
}

bool MazeValidator::fixIsolation(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>> visitedPath) {
    size_t row = maze.size();
    size_t col = maze[0].size();
    std::vector<std::pair<int,int>> orientation = {{0,1},{0,-1},{1,0},{-1,0}};
    bool isFixed = false;

    for (size_t i = 0; i < row && !isFixed; i++) {
        for (size_t j = 0; j < col && !isFixed; j++) {

            // find isolated path in maze
            if (maze[i][j] == '.' && !visitedPath[i][j]) {

                // check if surrounding is a wall
                for (size_t k = 0; k < orientation.size() && !isFixed; k++) {
                    int curr_x = i + orientation[k].first;
                    int curr_y = j + orientation[k].second;
                    
                    // validation to avoid out of bounds
                    bool wallInBounds = curr_x >= 0 && curr_x < static_cast<int>(row) &&
                                        curr_y >= 0 && curr_y < static_cast<int>(col);
                    if (wallInBounds) {
                        // check if adjacent element of 'x' is '.'
                        if(maze[curr_x][curr_y] == 'x') {
                            for (size_t m = 0; m < orientation.size(); m++) {
                                int temp_x = curr_x + orientation[m].first;
                                int temp_y = curr_y + orientation[m].second;

                                // validation to avoid out of bounds
                                bool inBounds = temp_x >= 0 && temp_x < static_cast<int>(row) &&
                                                temp_y >= 0 && temp_y < static_cast<int>(col);
                                if (inBounds) {
                                    // change the wall to '.'
                                    bool isInnerCell = curr_x > 0 && curr_x < static_cast<int>(row) - 1 && 
                                                    curr_y > 0 && curr_y < static_cast<int>(col) - 1;

                                    if (maze[temp_x][temp_y] == '.' && visitedPath[temp_x][temp_y] && isInnerCell) {
                                        // if current cell is not present in the set (meaning it hasn't been modified before)
                                        maze[curr_x][curr_y] = '.';
                                        std::cout << "Breaking wall at (" << curr_x << ", " << curr_y << ")\n";
                                        isFixed = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return isFixed;
}

bool MazeValidator::checkLoop(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>>& visitedWalls) {
    size_t row = maze.size();
    size_t col = maze[0].size();
    std::vector<std::pair<int,int>> orientation = {{0,1},{0,-1},{1,0},{-1,0}};

    // counting total number of walls
    int total_walls = 0;
    for (size_t i = 0; i < row; i++) {
        for (size_t j = 0; j < col; j++) {
            if (maze[i][j] == 'x') {
                total_walls++;
            }
        }
    }

    //find starting wall on outer corner
    std::pair<int, int> firstWall = {-1, -1};
    bool wallFound = false;
    for (size_t i = 0; i < col && !wallFound; i++) {
        if (maze[0][i] == 'x') {
            firstWall = {0, i};
            wallFound = true;
        }
    }

    // BFS traversible walls
    std::queue<std::pair<int,int>> q;
    int total_traversible_walls = 0;
    if (wallFound) {
        q.push(firstWall);
        visitedWalls[firstWall.first][firstWall.second] = true;
        total_traversible_walls++;
    }

    while (!q.empty()) {
        std::pair<int, int> current = q.front();
        q.pop();

        for (size_t i = 0; i < orientation.size(); i++) {
            // get top, bottom, right, left for each element and check if it is an unvisited path
            int temp_x = current.first + orientation[i].first;
            int temp_y = current.second + orientation[i].second;

            // validation to avoid out of bounds
            bool inBounds = (temp_x >= 0 && temp_x < static_cast<int>(row)
                            && temp_y >= 0 && temp_y < static_cast<int>(col));
            if (inBounds) {
                if(maze[temp_x][temp_y] == 'x' && !visitedWalls[temp_x][temp_y]) {
                    // if top/bottom/right/left is an unvisited path, put in queue
                    q.push({temp_x, temp_y});
                    visitedWalls[temp_x][temp_y] = true;
                    total_traversible_walls++;
                }
            }
        }
    }
    // if total traversible paths is less than total paths, isolation is detected
    return (total_traversible_walls < total_walls);
}

bool MazeValidator::fixLoop(std::vector< std::vector<char> >& maze, std::vector<std::vector<bool>> visitedWalls) {
    size_t row = maze.size();
    size_t col = maze[0].size();
    std::vector<std::pair<int,int>> orientation = {{0,1},{0,-1},{1,0},{-1,0}};
    bool isFixed = false;
    
    for (size_t i = 0; i < row && !isFixed; i++) {
        for (size_t j = 0; j < col && !isFixed; j++) {

            // find isolated wall in maze
            if (maze[i][j] == 'x' && !visitedWalls[i][j]) {

                // check if surrounding is a path
                for (size_t k = 0; k < orientation.size() && !isFixed; k++) {
                    int curr_x = i + orientation[k].first;
                    int curr_y = j + orientation[k].second;
                    
                    // validation to avoid out of bounds
                    bool pathInBounds = curr_x >= 0 && curr_x < static_cast<int>(row) &&
                                        curr_y >= 0 && curr_y < static_cast<int>(col);

                    // check if adjacent element is '.'
                    if(maze[curr_x][curr_y] == '.' && pathInBounds) {
                        for (size_t m = 0; m < orientation.size() && !isFixed; m++) {
                            int temp_x = curr_x + orientation[m].first;
                            int temp_y = curr_y + orientation[m].second;

                            // validation to avoid out of bounds
                            bool inBounds = temp_x >= 0 && temp_x < static_cast<int>(row) &&
                                            temp_y >= 0 && temp_y < static_cast<int>(col);
                            if (inBounds) {
                                // change the path to 'x'
                                bool isInnerCell = curr_x > 0 && curr_x < static_cast<int>(row) - 1 && 
                                                curr_y > 0 && curr_y < static_cast<int>(col) - 1;
                                if (maze[temp_x][temp_y] == 'x' && visitedWalls[temp_x][temp_y] && isInnerCell) {
                                    maze[curr_x][curr_y] = 'x';
                                    std::cout << "Creating wall at (" << curr_x << ", " << curr_y << ")\n";
                                    isFixed = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return isFixed;
}
 
#include "MazeRandomGenerator.h"

void MazeRandomGenerator::recursiveDivisionTesting(std::vector<std::vector<char>>& maze, int x1, int y1, int x2, int y2, bool lastDivisionHorizontal) {
    if (x2 - x1 <= 1 || y2 - y1 <= 1) {
        return;
    }
    
    // Testing mode: alternate direction based on last division
    bool horizontal;
    if (x1 == 1 && y1 == 1) {
        // This is the entire field - start with horizontal
        horizontal = true;
    } else {
        // Alternate: if last was horizontal, do vertical; if last was vertical, do horizontal
        horizontal = !lastDivisionHorizontal;
    }
    
    if (horizontal && y2 - y1 > 1) {
        // Find middle position for equal division, ensure odd-numbered row
        int wallY = (y1 + y2) / 2;
        // Make it odd-numbered
        if (wallY % 2 == 0) wallY++; 
        if (wallY >= y2) wallY = y2 - 1;
        
        // Draw the wall
        for (int x = x1; x <= x2; x++) {
            maze[wallY][x] = 'x';
        }
        
        // Place passage at center of wall (even-numbered column)
        int passageX = (x1 + x2) / 2;
        // Make it even-numbered
        if (passageX % 2 == 1) passageX++; 
        if (passageX > x2) passageX = x2;
        maze[wallY][passageX] = '.';
        
        // Recursively divide the two regions
        recursiveDivisionTesting(maze, x1, y1, x2, wallY - 1, true);
        recursiveDivisionTesting(maze, x1, wallY + 1, x2, y2, true);
        
    } else if (x2 - x1 > 1) {
        // Find middle position for equal division, ensure odd-numbered column
        int wallX = (x1 + x2) / 2;
        // Make it odd-numbered
        if (wallX % 2 == 0) wallX++;
        if (wallX >= x2) wallX = x2 - 1;
        
        // Draw the wall
        for (int y = y1; y <= y2; y++) {
            maze[y][wallX] = 'x';
        }
        
        // Place passage at center of wall (even-numbered row)
        int passageY = (y1 + y2) / 2;
        // Make it even-numbered
        if (passageY % 2 == 1) passageY++; 
        if (passageY > y2) passageY = y2;
        maze[passageY][wallX] = '.';
        
        // Recursively divide the two regions
        recursiveDivisionTesting(maze, x1, y1, wallX - 1, y2, false);
        recursiveDivisionTesting(maze, wallX + 1, y1, x2, y2, false);
    }
}

void MazeRandomGenerator::recursiveDivision(std::vector<std::vector<char>>& maze, int x1, int y1, int x2, int y2, std::mt19937& rng, bool testingMode, bool lastDivisionHorizontal) {
    if (testingMode) {
        recursiveDivisionTesting(maze, x1, y1, x2, y2, lastDivisionHorizontal);
        return;
    }
    
    if (x2 - x1 <= 1 || y2 - y1 <= 1) {
        return;
    }
    
    // Random choice of direction
    bool horizontal = (rng() % 2) == 0;
    
    if (horizontal && y2 - y1 > 1) {
        // Create horizontal wall on odd-numbered row
        int wallY;
        std::vector<int> oddRows;
        for (int y = y1 + 1; y < y2; y++) {
            if (y % 2 == 1) oddRows.push_back(y);
        }
        if (oddRows.empty()) return;
        wallY = oddRows[rng() % oddRows.size()];
        
        // Draw the wall
        for (int x = x1; x <= x2; x++) {
            maze[wallY][x] = 'x';
        }
        
        // Create passage on even-numbered column
        std::vector<int> evenCols;
        for (int x = x1; x <= x2; x++) {
            if (x % 2 == 0) evenCols.push_back(x);
        }
        if (!evenCols.empty()) {
            int passageX = evenCols[rng() % evenCols.size()];
            maze[wallY][passageX] = '.';
        }
        
        // Recursively divide the two regions
        recursiveDivision(maze, x1, y1, x2, wallY - 1, rng, testingMode, true);
        recursiveDivision(maze, x1, wallY + 1, x2, y2, rng, testingMode, true);
    } else if (x2 - x1 > 1) {
        // Create vertical wall on odd-numbered column
        int wallX;
        std::vector<int> oddCols;
        for (int x = x1 + 1; x < x2; x++) {
            if (x % 2 == 1) oddCols.push_back(x);
        }
        if (oddCols.empty()) return;
        wallX = oddCols[rng() % oddCols.size()];
        
        // Draw the wall
        for (int y = y1; y <= y2; y++) {
            maze[y][wallX] = 'x';
        }
        
        // Create passage on even-numbered row
        std::vector<int> evenRows;
        for (int y = y1; y <= y2; y++) {
            if (y % 2 == 0) evenRows.push_back(y);
        }
        if (!evenRows.empty()) {
            int passageY = evenRows[rng() % evenRows.size()];
            maze[passageY][wallX] = '.';
        }
        
        // Recursively divide the two regions
        recursiveDivision(maze, x1, y1, wallX - 1, y2, rng, testingMode, false);
        recursiveDivision(maze, wallX + 1, y1, x2, y2, rng, testingMode, false);
    }
}

bool MazeRandomGenerator::hasPath(const std::vector<std::vector<char>>& maze, std::pair<int, int> start, std::pair<int, int> end) {
    int height = maze.size();
    int width = maze[0].size();
    
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::queue<std::pair<int, int>> queue;
    
    queue.push(start);
    visited[start.first][start.second] = true;
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    
    while (!queue.empty()) {
        auto current = queue.front();
        queue.pop();
        
        if (current == end) {
            return true;
        }
        
        for (int i = 0; i < 4; i++) {
            int newY = current.first + dy[i];
            int newX = current.second + dx[i];
            
            if (newY >= 0 && newY < height && newX >= 0 && newX < width &&
                !visited[newY][newX] && maze[newY][newX] == '.') {
                visited[newY][newX] = true;
                queue.push({newY, newX});
            }
        }
    }
    
    return false;
}

void MazeRandomGenerator::ensurePathExists(std::vector<std::vector<char>>& maze, std::pair<int, int> entry, std::pair<int, int> exit) {
    if (hasPath(maze, entry, exit)) {
        // Path already exists
        return; 
    }
    
    // Very minimal approach: just open the cells immediately adjacent to entry/exit
    int entryY = entry.first, entryX = entry.second;
    int exitY = exit.first, exitX = exit.second;
    
    // Ensure entry connects to interior (open one adjacent cell)
    if (entryY == 0 && entryY + 1 < (int)maze.size()) {
        // Open cell below entry
        maze[entryY + 1][entryX] = '.'; 
    } else if (entryY == (int)maze.size() - 1 && entryY - 1 >= 0) {
        // Open cell above entry
        maze[entryY - 1][entryX] = '.'; 
    } else if (entryX == 0 && entryX + 1 < (int)maze[0].size()) {
        // Open cell to right of entry
        maze[entryY][entryX + 1] = '.'; 
    } else if (entryX == (int)maze[0].size() - 1 && entryX - 1 >= 0) {
        // Open cell to left of entry
        maze[entryY][entryX - 1] = '.'; 
    }
    
    // Ensure exit connects to interior (open one adjacent cell)
    if (exitY == 0 && exitY + 1 < (int)maze.size()) {
        // Open cell below exit
        maze[exitY + 1][exitX] = '.'; 
    } else if (exitY == (int)maze.size() - 1 && exitY - 1 >= 0) {
        // Open cell above exit
        maze[exitY - 1][exitX] = '.'; 
    } else if (exitX == 0 && exitX + 1 < (int)maze[0].size()) {
        // Open cell to right of exit
        maze[exitY][exitX + 1] = '.'; 
    } else if (exitX == (int)maze[0].size() - 1 && exitX - 1 >= 0) {
        // Open cell to left of exit
        maze[exitY][exitX - 1] = '.'; 
    }
    
    // If still no path, open just one connecting cell in the middle
    if (!hasPath(maze, entry, exit)) {
        int midY = (entryY + exitY) / 2;
        int midX = (entryX + exitX) / 2;
        if (midY >= 0 && midY < (int)maze.size() && midX >= 0 && midX < (int)maze[0].size()) {
            maze[midY][midX] = '.';
        }
    }
}

void MazeRandomGenerator::ensureMinimalPath(std::vector<std::vector<char>>& maze, std::pair<int, int> entry, std::pair<int, int> exit) {
    if (hasPath(maze, entry, exit)) {
        // Path already exists
        return; 
    }
    
    // Only open the minimal cells needed - just ensure entry and exit connect to interior
    int entryY = entry.first, entryX = entry.second;
    int exitY = exit.first, exitX = exit.second;
    
    // Ensure entry connects to interior
    if (entryY == 0) {
        // Open cell below entry
        maze[1][entryX] = '.'; 
    } else if (entryY == (int)maze.size() - 1) {
        // Open cell above entry
        maze[entryY - 1][entryX] = '.'; 
    } else if (entryX == 0) {
        // Open cell to right of entry
        maze[entryY][1] = '.'; 
    } else if (entryX == (int)maze[0].size() - 1) {
        // Open cell to left of entry
        maze[entryY][entryX - 1] = '.'; 
    }
    
    // Ensure exit connects to interior
    if (exitY == 0) {
        // Open cell below exit
        maze[1][exitX] = '.'; 
    } else if (exitY == (int)maze.size() - 1) {
        // Open cell above exit
        maze[exitY - 1][exitX] = '.'; 
    } else if (exitX == 0) {
        // Open cell to right of exit
        maze[exitY][1] = '.'; 
    } else if (exitX == (int)maze[0].size() - 1) {
        // Open cell to left of exit
        maze[exitY][exitX - 1] = '.'; 
    }
}

void MazeRandomGenerator::addRandomObstacles(std::vector<std::vector<char>>& maze, std::mt19937& rng) {
    unsigned int height = maze.size();
    unsigned int width = maze[0].size();
    
    // Find entry and exit points first
    std::vector<std::pair<int, int>> openings;
    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            if (maze[y][x] == '.' && (y == 0 || y == height - 1 || x == 0 || x == width - 1)) {
                openings.push_back({y, x});
            }
        }
    }
    
    // Add random internal walls for increased complexity
    // Reduced to 4% to be less aggressive
    int numObstacles = (width * height) / 25; 
    
    for (int i = 0; i < numObstacles; i++) {
        int x = 1 + (rng() % (width - 2));
        int y = 1 + (rng() % (height - 2));
        
        // Only place obstacle if it's currently empty
        if (maze[y][x] == '.') {
            maze[y][x] = 'x';
            
            // Check if path still exists after placing this obstacle
            if (openings.size() >= 2) {
                if (!hasPath(maze, openings[0], openings[1])) {
                    // If path is blocked, remove this obstacle
                    maze[y][x] = '.';
                }
            }
        }
    }
}


void MazeRandomGenerator::generateRandomMaze(std::vector<std::vector<char>>& maze, unsigned int width, unsigned int height, bool testingMode) {
    maze.resize(height);
    for (unsigned int i = 0; i < height; i++) {
        maze[i].resize(width, '.');
    }
    
    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
                maze[y][x] = 'x';
            }
        }
    }
    
    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    
    if (testingMode) {
        // Testing mode: use deterministic recursive division
        recursiveDivisionTesting(maze, 1, 1, width - 2, height - 2, false);
    } else {
        // Normal mode: use random algorithm
        recursiveDivision(maze, 1, 1, width - 2, height - 2, rng, false, false);
    }
    
    // Create single entrance/exit point (same location for entry and exit)
    std::vector<std::pair<int, int>> possibleOpenings;
    
    // Find possible opening locations on all outer walls - check even positions
    // Top wall
    for (unsigned int x = 2; x < width - 1; x += 2) {
        if (maze[1][x] == '.') {
            possibleOpenings.push_back({0, x});
        }
    }
    // Left wall
    for (unsigned int y = 2; y < height - 1; y += 2) {
        if (maze[y][1] == '.') {
            possibleOpenings.push_back({y, 0});
        }
    }
    // Bottom wall
    for (unsigned int x = 2; x < width - 1; x += 2) {
        if (maze[height-2][x] == '.') {
            possibleOpenings.push_back({height-1, x});
        }
    }
    // Right wall
    for (unsigned int y = 2; y < height - 1; y += 2) {
        if (maze[y][width-2] == '.') {
            possibleOpenings.push_back({y, width-1});
        }
    }
    
    // Create single entrance/exit point
    if (testingMode) {
        // Testing mode: deterministic placement - use first available
        if (!possibleOpenings.empty()) {
            maze[possibleOpenings[0].first][possibleOpenings[0].second] = '.';
        } else {
            // Force create opening at top wall, even position
            maze[0][2] = '.';
            // Ensure connection to interior
            maze[1][2] = '.';
        }
    } else {
        // Normal mode: random placement
        if (!possibleOpenings.empty()) {
            int openingIndex = rng() % possibleOpenings.size();
            maze[possibleOpenings[openingIndex].first][possibleOpenings[openingIndex].second] = '.';
        } else {
            // Force create opening at top wall, even position
            maze[0][2] = '.';
            // Ensure connection to interior
            maze[1][2] = '.';
        }
    }
    
    // Final validation: ensure the single opening connects to the maze interior
    if (!testingMode) {
        // Find the single opening
        std::pair<int, int> opening = {-1, -1};
        for (unsigned int y = 0; y < height; y++) {
            for (unsigned int x = 0; x < width; x++) {
                if (maze[y][x] == '.' && (y == 0 || y == height - 1 || x == 0 || x == width - 1)) {
                    opening = {y, x};
                    break;
                }
            }
            if (opening.first != -1) break;
        }
        
        // Ensure the opening connects to interior
        if (opening.first != -1) {
            int y = opening.first, x = opening.second;
            // Check adjacent interior cell and ensure it's open
            if (y == 0 && y + 1 < (int)height) {
                maze[y + 1][x] = '.';
            } else if (y == (int)height - 1 && y - 1 >= 0) {
                maze[y - 1][x] = '.';
            } else if (x == 0 && x + 1 < (int)width) {
                maze[y][x + 1] = '.';
            } else if (x == (int)width - 1 && x - 1 >= 0) {
                maze[y][x - 1] = '.';
            }
        }
    }
}
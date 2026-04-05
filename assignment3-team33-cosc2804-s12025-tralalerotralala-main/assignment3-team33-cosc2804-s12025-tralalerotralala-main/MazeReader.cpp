#include "MazeReader.h"

bool MazeReader::readBasePoint(mcpp::Coordinate& start, int mode){
    std::string input="";
    bool success = true;

    mcpp::MinecraftConnection mc;

    while (input != "done") {
        std::cout << "In Minecraft, navigate to where you need the maze" << std::endl;
        std::cout << "to be built and type - done: " << std::endl;
        
        std::cin >> input;
        if(std::cin.fail()){
        success = false;
        }
    }

    if(success){
        if (mode == 1) {
            mc.doCommand("teleport 4848 71 4369"); // teleport player during test mode
        }
        start = mc.getPlayerPosition() + mcpp::Coordinate(1,0,1);
    }else{
        std::cout << "Basepoint is not correct." << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }
    
    return success;
   
    
}

bool MazeReader::readLengthWidth(unsigned int& xlength, unsigned int& zlength){

    bool success = false;
    bool isValid = false;
    // keep prompting the user if invalid length and width
    while (!isValid) {
        bool isPositive = false;
        bool isOdd = false;

        std::cout << "Enter the length and width of maze: " << std::endl;
        int x_length, z_length;
        std::cin >> x_length;
        std::cin >> z_length;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Length and width should be two integers!" << std::endl;
        }
        else {
            if (x_length <= 0 || z_length <= 0){
                std::cout << "Length and width should be positive!" << std::endl;
            }
            else { isPositive = true; }

            if (isPositive) {
                if (x_length%2 == 0 || z_length%2 == 0){
                    std::cout << "Length and width should to be odd numbers!" << std::endl;
                }
                else { isOdd = true; }
            }

            if (isPositive && isOdd) {
                // cast back to unsigned int
                xlength = static_cast<unsigned int>(x_length);
                zlength = static_cast<unsigned int>(z_length);
                success = true;
                isValid = true;
            }
        }
    }
    return success;
}

bool MazeReader::readMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& basePoint, int mode){

    MazeBuilder builder;
    MazeValidator validator;

    unsigned int xlength = 0;
    unsigned int zlength = 0;

    bool success = readBasePoint(basePoint, mode);

    if(success){
        success = readLengthWidth(xlength, zlength);
    }

    if(success){
        bool validStructure = false;
        while (!validStructure) {
            std::cout << "Enter the maze structure: " << std::endl;

            unsigned int charsRead = 0;
            char readC;

            maze.resize(zlength);
            for (unsigned int z = 0; z < zlength; z++){
                maze[z].resize(xlength);
                for (unsigned int x = 0; x < xlength; x++){
                    if(std::cin.good()){
                        std::cin >> readC;
                        if(readC == 'x' || readC == '.'){
                            maze[z][x] = readC;
                            ++charsRead;
                        }
                    }
                }
            }

            // input validation: the maze structure adheres to the specified height and width, and uses only valid characters.
            if (charsRead != (xlength * zlength)) {
                std::string errorString = "Structure not correct - only read ";
                errorString += std::to_string(charsRead);
                errorString += " characters instead of ";
                std::cout << errorString;
                std::cout << zlength * zlength << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }
            else {
                validStructure = true;
            }
        }

        // checks if entrance is valid
        std::pair<int, int> entrance = builder.findEntrance(maze, basePoint);
        int entrancesFound = 0;
        bool badEntrance = validator.invalidEntrance(maze, entrancesFound);

        // define 2D vector of size row and col, initialized to false
        std::vector<std::vector<bool>> visitedPath(maze.size(), std::vector<bool>(maze[0].size(), false));
        std::vector<std::vector<bool>> visitedWalls(maze.size(), std::vector<bool>(maze[0].size(), false));

        // checks if isolation or loop are present
        bool isolationPresent = validator.checkIsolation(maze, entrance, visitedPath);
        bool loopPresent = validator.checkLoop(maze, visitedWalls);

        if (badEntrance || isolationPresent || loopPresent) {
            std::cout << "Errors detected. Would you like to automatically fix them? (y/n)" << std::endl;
            std::string input = "";
            std::cin >> input;
            if (input == "y" || input == "Y") {
                if (badEntrance) {
                    validator.fixEntrance(maze, entrancesFound);
                    entrance = builder.findEntrance(maze, basePoint);
                }

                // loop until no isolations or loops are present
                bool fixedSomething = true;
                while (fixedSomething) {
                    fixedSomething = false;

                    std::vector<std::vector<bool>> visitedPath(maze.size(), std::vector<bool>(maze[0].size(), false));
                    std::vector<std::vector<bool>> visitedWalls(maze.size(), std::vector<bool>(maze[0].size(), false));

                    // check and fix isolation
                    // if no isolation, 'fixedSomething' will be false and quit
                    if (validator.checkIsolation(maze, entrance, visitedPath)) { 
                        validator.fixIsolation(maze, visitedPath);
                        fixedSomething = true;
                    }

                    //check and fix loop
                    if (validator.checkLoop(maze, visitedWalls)) {
                        validator.fixLoop(maze, visitedWalls);
                        fixedSomething = true;
                    }
                }
            }
        }
    }
    
    return success;
    
}


void MazeReader::printMaze(std::vector< std::vector<char> >& maze, mcpp::Coordinate& coords){
    mcpp::MinecraftConnection mc;
    std::cout << "**Printing Maze Structure**" << std::endl;
    
    for (unsigned int z = 0; z < maze.size(); z++){
        for (unsigned int x = 0; x < maze[0].size(); x++){
            if(maze[z][x] == 'x'){
                std::cout << 'x';
            }else{
                std::cout << '.';
            }
        }
        std::cout << std::endl;
    }
    std::cout << "**End Printing Maze**" << std::endl;
    std::cout << std::endl;
}
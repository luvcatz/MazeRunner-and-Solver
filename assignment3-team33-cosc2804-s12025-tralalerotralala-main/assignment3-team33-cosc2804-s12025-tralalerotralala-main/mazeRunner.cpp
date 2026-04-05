#include <iostream>
#include <exception>
#include <memory>

#include <mcpp/mcpp.h>

#include "MazeBuilder.h"
#include "MazeRandomGenerator.h"
#include "MazeReader.h"
#include "MazeSolver.h"
#include "MenuUtils.h"
#include "TerrainLinkedList.h"
#include "TerrainNode.h"
#include "mcpp/mcpp.h"

#define NORMAL_MODE 0
#define TESTING_MODE 1

enum States{
    ST_Main,
    ST_GetMaze,
    ST_SolveMaze,
    ST_Creators,
    ST_Exit
};

int main(int argc, char** argv){

    bool mode = NORMAL_MODE;
    States curState = ST_Main;
    
    try{
        //Read the mode
        if(argc > 1){
            if(argc > 2){
                throw std::invalid_argument
                    ("Can only read one command line argument, you entered more");
            }
            std::string input(argv[1]);
            if(input == "-testmode"){
                mode = TESTING_MODE;
                std::cout << "Mode " << mode << ": Running in TESTMODE" << std::endl;
                mcpp::MinecraftConnection mc;
            }else{
                throw std::invalid_argument
                    ("Enter argument `-testmode` if you need to operate in testing mode");
            }
        }
    }catch(std::invalid_argument& e){
        std::cout << "Invalid argument: " << e.what() << std::endl;
    }catch(std::exception& e){
        std::cout << e.what() << std::endl;
    }

    printStartText();

    std::vector< std::vector<char> > mazeStructure;
    mcpp::Coordinate basePoint(0,0,0);
    TerrainLinkedList terrainNode;
    TerrainLinkedList mazeNode;

    MazeReader reader;
    MazeRandomGenerator generator;
    MazeBuilder builder;
    MazeSolver solver;

    //State machine for menu        
    while (curState != ST_Exit)
    {
        
        if(curState == ST_Main){
            //In main menu
            printMainMenu();

            int menuItem = 0;

            std::cin >> menuItem;
            if(menuItem == 1){
                curState = ST_GetMaze;
            }else if(menuItem == 2){
                
                //Build maze
                builder.flattenTerrain(basePoint, mazeStructure, terrainNode);
                builder.buildMaze(mazeStructure, basePoint, mazeNode);
                
            }else if(menuItem == 3){
                curState = ST_SolveMaze;
            }else if(menuItem == 4){
                curState = ST_Creators;
            }else if(menuItem == 5){
                curState = ST_Exit;
            }else{
                std::cout << "Input Error: Enter a number between 1 and 5 ...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }
        } else if(curState == ST_GetMaze){
            //In getMaze menu
            printGenerateMazeMenu();

            int menuItem = 0;

            std::cin >> menuItem;
            if(menuItem == 1){
                // Reading Maze from terminal
                bool success = reader.readMaze(mazeStructure, basePoint, mode);
                if(success){
                    std::cout << "Maze read successfully" << std::endl;
                    curState = ST_Main;
                    reader.printMaze(mazeStructure, basePoint);
                }

            }else if(menuItem == 2){
                unsigned int xlength = 0;
                unsigned int zlength = 0;
                
                bool success = reader.readBasePoint(basePoint, mode);
                if(success){
                    success = reader.readLengthWidth(xlength, zlength);
                }
                
                if(success){
                    generator.generateRandomMaze(mazeStructure, xlength, zlength, mode == TESTING_MODE);
                    std::cout << "Random maze generated successfully" << std::endl;
                    curState = ST_Main;
                    builder.flattenTerrain(basePoint, mazeStructure, terrainNode);
                    builder.buildMaze(mazeStructure, basePoint, mazeNode);
                }
                
            }else if(menuItem == 3){
                curState = ST_Main;
            }else{
                std::cout << "Input Error: Enter a number between 1 and 3 ...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }

        } else if(curState == ST_SolveMaze){
            printSolveMazeMenu();

            int menuItem = 0;

            std::cin >> menuItem;
            if(menuItem == 1){
                //Solve Manually
                solver.solvingManually(mazeStructure, basePoint, mode);

            }else if(menuItem == 2){
                // Show Escape Route
                solver.escapeRouteFunction();
            }else if(menuItem == 3){
                curState = ST_Main;
            }else{
                std::cout << "Error: input a valid number between 1 and 3...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
             }

        }else if(curState == ST_Creators){
            printTeamInfo();
            curState = ST_Main;
        }

    }

    printExitMassage();
    //if (mazeStructure.size() > 0) {
        builder.removeMaze(mazeNode);
        builder.removeEntrance(mazeStructure, basePoint);
        builder.restoreTerrain(terrainNode, basePoint);
    //}

    return EXIT_SUCCESS;

}
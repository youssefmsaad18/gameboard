cmake_minimum_required(VERSION 4.3)
project(Assignment_3_Files_20261203T085846Z_1_001)

set(CMAKE_CXX_STANDARD 23)

include_directories("Assignment-3 Files")

add_executable(Assignment_3_Files_20261203T085846Z_1_001
        "Assignment-3 Files/BoardGame_Framework.h"
        "Assignment-3 Files/main.cpp"
        "Assignment-3 Files/XO_Game.cpp"
        "Assignment-3 Files/XO_Game.h"
        "Assignment-3 Files/Numerical_Game.cpp"
        "Assignment-3 Files/Numerical_Game.h"
        "Assignment-3 Files/InfinityXO_Game.cpp"
        "Assignment-3 Files/InfinityXO_Game.h"
        "Assignment-3 Files/PyramidXO_Game.cpp"
        "Assignment-3 Files/fourxfour.cpp"
        "Assignment-3 Files/fourxfour.h")

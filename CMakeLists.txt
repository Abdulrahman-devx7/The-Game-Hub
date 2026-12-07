cmake_minimum_required(VERSION 4.2)
project(board_game)

set(CMAKE_CXX_STANDARD 20)

add_executable(board_game main.cpp
        BoardGame_Framework.h
        XO_Game.cpp
        InfinityXO.h
        Obstacles_Game.cpp)

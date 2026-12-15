cmake_minimum_required(VERSION 4.2)
project(board_game)

set(CMAKE_CXX_STANDARD 20)

add_executable(board_game
        BoardGame_Framework.h
        InfinityXO.h
        Obstacles_Game.h
        PlaceholderGame.h
        PlaceholderGame.h
        GameHub.h
        "The Game Hub.cpp"
        "five_by_five_XO.h"
        "Word_XO.h")

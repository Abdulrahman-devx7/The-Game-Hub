#pragma once

#include <iostream>
#include <limits>
#include <map>
#include <memory>

#include "IGame.h"
#include "PlaceholderGame.h"
#include "GameLauncher.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "five_by_five_XO.h"
#include "Word_XO.h"
#include "MisereXO.h"
#include "DiamondXO.h"
#include "FourByFourXO.h"
#include "PyramidXO.h"
#include "Obstacles_Game.h"
#include "InfinityXO.h"
#include "MemoryXO.h"

enum class GameChoice
{
    SUS = 1,
    FOUR_IN_A_ROW = 2,
    FIVE_BY_FIVE_XO = 3,
    WORD_XO = 4,
    MISERE_XO = 5,
    DIAMOND_XO = 6,
    FOUR_BY_FOUR_XO = 7,
    PYRAMID_XO = 8,
    OBSTACLES_XO = 9,
    INFINITY_XO = 10,
    MEMORY_XO = 11
};

class GameHub
{
private:
    std::map<GameChoice, std::unique_ptr<IGame>> games;

    void display_menu() const
    {
        std::cout << "\n====================================\n"
                  << "       FCAI Board Games Hub\n"
                  << "====================================\n";
        for (const auto &[choice, game] : games)
        {
            std::cout << static_cast<int>(choice) << ". " << game->get_name() << "\n";
        }
        std::cout << "0. Exit\n"
                  << "Choose a game: ";
    }

public:
    GameHub()
    {
        games[GameChoice::SUS] = std::make_unique<GameLauncher<char, SUSBoard, SUSConsoleUI>>("SUS");
        games[GameChoice::FOUR_IN_A_ROW] = std::make_unique<GameLauncher<char, FourInARowBoard, FourInARowConsoleUI>>("Four-in-a-row");
        games[GameChoice::FIVE_BY_FIVE_XO] = std::make_unique<GameLauncher<char, five_by_fiveBoard, five_by_fiveConsoleUI>>("5 x 5 Tic-Tac-Toe");
        games[GameChoice::WORD_XO] = std::make_unique<GameLauncher<char, WordBoard, WordConsoleUI>>("Word Tic-Tac-Toe");
        games[GameChoice::MISERE_XO] = std::make_unique<GameLauncher<char, MisereXOBoard, MisereXOConsoleUI>>("Misere Tic-Tac-Toe");
        games[GameChoice::DIAMOND_XO] = std::make_unique<GameLauncher<char, DiamondXOBoard, DiamondXOConsoleUI>>("Diamond Tic-Tac-Toe");
        games[GameChoice::FOUR_BY_FOUR_XO] = std::make_unique<GameLauncher<char, FourByFourXOBoard, FourByFourXOConsoleUI>>("4 x 4 Tic-Tac-Toe");
        games[GameChoice::PYRAMID_XO] = std::make_unique<GameLauncher<char, PyramidXOBoard, PyramidXOConsoleUI>>("Pyramid Tic-Tac-Toe");
        games[GameChoice::OBSTACLES_XO] = std::make_unique<GameLauncher<char, ObstaclesBoard, ObstaclesConsoleUI>>("Obstacles Tic-Tac-Toe");
        games[GameChoice::INFINITY_XO] = std::make_unique<GameLauncher<char, InfinityXOBoard, InfinityXOConsoleUI>>("Infinity Tic-Tac-Toe");
        games[GameChoice::MEMORY_XO] = std::make_unique<GameLauncher<char,MemoryXOBoard, MemoryXOConsoleUI>>("Memory Tic-Tac-Toe");
    }

    void run()
    {
        while (true)
        {
            display_menu();

            int choice = -1;
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (choice == 0)
            {
                break;
            }

            auto it = games.find(static_cast<GameChoice>(choice));
            if (it != games.end())
            {
                it->second->execute();
            }
            else
            {
                std::cout << "Invalid choice. Try again.\n";
            }
        }
    }
};

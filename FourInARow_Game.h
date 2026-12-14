#pragma once

#include "BoardGame_Framework.h"
#include "FourInARow_AI.h"

#include <iostream>
#include <array>
#include <memory>
#include <vector>
#include <string>
#include <stdexcept>

class FourInARowBoard : public bgf::Board<char>
{
public:
    FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

    bool update_board(const bgf::Move<char>& move) override
    {
        int col = move.get_y();
        char sym = move.get_symbol();

        if (col < 0 || col >= columns)
            return false;

        for (int r = rows - 1; r >= 0; r--)
        {
            if (board[r][col] == ' ')
            {
                board[r][col] = sym;
                n_moves++;
                return true;
            }
        }

        return false;
    }

    bool is_win(const bgf::Player<char>& player) const override
    {
        char sym = player.get_symbol();


        for (int r = 0; r < rows; r++)
        {
            for (int c = 0; c <= columns - 4; c++)
            {
                if (board[r][c] == sym &&
                    board[r][c + 1] == sym &&
                    board[r][c + 2] == sym &&
                    board[r][c + 3] == sym)
                    return true;
            }
        }


        for (int r = 0; r <= rows - 4; r++)
        {
            for (int c = 0; c < columns; c++)
            {
                if (board[r][c] == sym &&
                    board[r + 1][c] == sym &&
                    board[r + 2][c] == sym &&
                    board[r + 3][c] == sym)
                    return true;
            }
        }


        for (int r = 0; r <= rows - 4; r++)
        {
            for (int c = 0; c <= columns - 4; c++)
            {
                if (board[r][c] == sym &&
                    board[r + 1][c + 1] == sym &&
                    board[r + 2][c + 2] == sym &&
                    board[r + 3][c + 3] == sym)
                    return true;
            }
        }


        for (int r = 3; r < rows; r++)
        {
            for (int c = 0; c <= columns - 4; c++)
            {
                if (board[r][c] == sym &&
                    board[r - 1][c + 1] == sym &&
                    board[r - 2][c + 2] == sym &&
                    board[r - 3][c + 3] == sym)
                    return true;
            }
        }

        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return n_moves == rows * columns && !is_win(player);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override
    {
        std::vector<bgf::Move<char>> moves;

        for (int c = 0; c < columns; c++)
        {
            if (board[0][c] == ' ')
            {
                moves.emplace_back(0, c, symbol);
            }
        }

        return moves;
    }
};


class FourInARowConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override
    {
        std::string name1, name2;
        int type1, type2;

        std::cout << "Enter Player 1 (X) name: ";
        std::cin >> name1;

        std::cout << "Choose type (1. Human, 2. Random AI, 3. Smart AI): ";
        std::cin >> type1;

        std::cout << "Enter Player 2 (O) name: ";
        std::cin >> name2;

        std::cout << "Choose type (1. Human, 2. Random AI, 3. Smart AI): ";
        std::cin >> type2;

        auto create_player = [](
            const std::string& name,
            char symbol,
            int type
            ) -> std::shared_ptr<bgf::Player<char>>
            {
                if (type == 2)
                {
                    return std::make_shared<bgf::RandomPlayer<char>>(
                        name, symbol
                    );
                }

                if (type == 3)
                {
                    return std::make_shared<FourInARowAIPlayer>(
                        name, symbol
                    );
                }

                return std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN
                );
            };

        auto p1 = create_player(name1, 'X', type1);
        auto p2 = create_player(name2, 'O', type2);

        return { p1, p2 };
    }

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override
    {
        int col;
        std::string input;

        while (true)
        {
            std::cout << player.get_name() << " ("
                << player.get_symbol()
                << ") enter column (0-6): ";

            if (!(std::cin >> input))
                return std::nullopt;

            try
            {
                size_t pos;
                col = std::stoi(input, &pos);

                if (pos != input.length() || col < 0 || col > 6)
                {
                    std::cout << "Invalid input. Enter a column from 0 to 6.\n";
                    continue;
                }

                return bgf::Move<char>(
                    0, col, player.get_symbol()
                );
            }
            catch (const std::exception&)
            {
                std::cout << "Invalid input. Enter a column from 0 to 6.\n";
            }
        }
    }
};

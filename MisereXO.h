#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class MisereXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    MisereXOBoard()
        : bgf::Board<char>(3, 3, BLANK)
    {
    }

    bool update_board(const bgf::Move<char>& move) override
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != BLANK)
        {
            return false;
        }

        board[x][y] = sym;
        ++n_moves;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override
    {
        return false;
    }

    bool is_lose(const bgf::Player<char>& player) const override
    {
        char s = player.get_symbol();

        for (int i = 0; i < 3; ++i)
        {
            if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
                (board[0][i] == s && board[1][i] == s && board[2][i] == s))
            {
                return true;
            }
        }

        return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
            (board[0][2] == s && board[1][1] == s && board[2][0] == s);

    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return n_moves == 9 && !is_lose(player);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override
    {
        std::vector<bgf::Move<char>> moves;
        moves.reserve(9 - n_moves);

        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < columns; ++j)
            {
                if (board[i][j] == BLANK)
                {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }

        return moves;
    }
};

class MisereXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    MisereXOConsoleUI()
        : bgf::ConsoleUI<char>(3)
    {
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override
    {
        auto create_player =
            [this](const std::string& label, char symbol)
            -> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);

            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

            case bgf::PlayerType::AI:
                std::cout << "There is no smart AI player to play with in this game.\nA random computer is going to play instead\n\n";
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(
                    name,
                    symbol,
                    bgf::PlayerType::HUMAN
                );
            }
        };

        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')
        };
    }

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override
    {
        int x, y;

        std::cout << "\n" << player.get_name()
                  << " (" << player.get_symbol()
                  << "), enter x and y (0 to 2): ";

        while (!(std::cin >> x >> y) ||
               x < 0 || x > 2 ||
               y < 0 || y > 2)
        {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid input. Please enter two numbers "
                      << "between 0 and 2: ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};

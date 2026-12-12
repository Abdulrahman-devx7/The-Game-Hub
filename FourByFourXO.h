#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <limits>

class FourByFourXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    FourByFourXOBoard() : bgf::Board<char>(4, 4, BLANK) 
    {
        // start board
        board[0] = {'O', 'X', 'O', 'X'};
        board[3] = {'X', 'O', 'X', 'O'};
    }

    bool update_board(const bgf::Move<char> &move)
    {   
        /**
         * get (from_x, from_y) and (to_x, to_y)
         * check if them are in the bounders and the difference between them is equal to 1 to be valid move
         */
        int from_x = move.get_origin()->first;
        int from_y = move.get_origin()->second;
        int to_x = move.get_x();
        int to_y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y) ||
            board[from_x][from_y] != sym || board[to_x][to_y] != BLANK ||
            abs(to_x - from_x) + abs(to_y - from_y) != 1)
        {
            return false;
        }
        board[from_x][from_y] = BLANK;
        board[to_x][to_y] = sym;
        ++n_moves;
        return true;
    }

    bool is_win(const bgf::Player<char> &player) const
    {
        char s = player.get_symbol();

        // check vertical and horizontal
        for (int start = 0; start < 2; ++start)
        {
            for (int row_col = 0; row_col < 4; ++row_col)
            {
                if ((board[row_col][start] == s && board[row_col][start + 1] == s && board[row_col][start + 2] == s) ||
                    (board[start][row_col] == s && board[start + 1][row_col] == s && board[start + 2][row_col] == s))
                {
                    return true;
                }
            }
        }

        for (int row = 0; row < 2; ++row)
        {
            for (int col = 0; col < 2; ++col)
            {
                // check the main diagonal (\), the reverse main diagonal (/)
                if ((board[row][col] == s && board[row + 1][col + 1] == s && board[row + 2][col + 2] == s) ||
                    (board[row][col + 2] == s && board[row + 1][col + 1] == s && board[row + 2][col] == s))
                {
                    return true;
                }
            }
        }
        return false;
    }

    bool is_draw(const bgf::Player<char> &player) const
    {
        /**
         * test if current player is win or not
         * and test if the next player has a any valid move or not
         * and make a limit of moves
         */
        char opponent_symbol = (player.get_symbol() == 'X'? 'O':'X');
        return !is_win(player) && (n_moves >= 50 || get_valid_moves(opponent_symbol).empty());
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> moves;
        // check neighbors of the current symbol and save them
        for (int row = 0; row < rows; ++row)
        {
            for (int col = 0; col < columns; ++col)
            {
                if (board[row][col] == symbol)
                {
                    int for_row[] = {1, 0, -1, 0};
                    int for_col[] = {0, 1, 0, -1};
                    for (int i = 0; i < 4; i++)
                    {
                        if (in_bounds(row + for_row[i], col + for_col[i]) && board[row + for_row[i]][col + for_col[i]] == BLANK)
                            moves.emplace_back(row + for_row[i], col + for_col[i], symbol, row, col);
                    }
                }
            }
        }
        return moves;
    }
};

class FourByFourXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    FourByFourXOConsoleUI() : bgf::ConsoleUI<char>(3) {}

    bgf::PlayerType prompt_player_type(const std::string &label)
    {
        // some changes for delete AI mode
        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n>";
        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 2)
            return bgf::PlayerType::RANDOM;
        return bgf::PlayerType::HUMAN;
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players()
    {
        // some changes for delete AI mode
        auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };

        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')};
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player)
    {
        // get from_x and from_y and to_x, and to_y and test them
        int from_x, from_y, to_x, to_y;
        std::cout << "\n"
                  << player.get_name() << " (" << player.get_symbol()
                  << "), enter from_x and from_y (0 to 3): ";

        while (!(std::cin >> from_x >> from_y) || from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 3: ";
        }

        std::cout << "\nenter to_x and to_y (0 to 3): ";

        while (!(std::cin >> to_x >> to_y) || to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 3: ";
        }

        return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
    }
}; 
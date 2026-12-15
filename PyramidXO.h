#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <iostream>
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include <limits>
#include <array>

class PyramidXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    PyramidXOBoard() : bgf::Board<char>(3, 5, BLANK)
    {
        board[0] = {'#', '#', ' ', '#', '#'};
        board[1] = {'#', ' ', ' ', ' ', '#'};
    }

    bool update_board(const bgf::Move<char> &move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != BLANK)
            return false;

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    bool is_win(const bgf::Player<char> &player) const
    {
        char s = player.get_symbol();

        // check vertical and horizontal
        if (board[0][2] == s && board[1][2] == s && board[2][2] == s)
            return true;
        if (board[1][1] == s && board[1][2] == s && board[1][3] == s)
            return true;
        for (int start = 0; start < 3; start++)
        {
            if (board[2][start] == s && board[2][start + 1] == s && board[2][start + 2] == s)
                return true;
        }

        // check the main diagonal (\), the reverse main diagonal (/)
        return (board[0][2] == s && board[1][3] == s && board[2][4] == s) ||
               (board[0][2] == s && board[1][1] == s && board[2][0] == s);
    }

    bool is_draw(const bgf::Player<char> &player) const
    {
        return n_moves == 9 && !is_win(player);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const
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

class PyramidXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    PyramidXOConsoleUI() : bgf::ConsoleUI<char>(3)
    {
    }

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
    
    void display_board_matrix(const std::vector<std::vector<char>> &matrix) const
    {
        using namespace std;
        if (matrix.empty() || matrix[0].empty())
            return;

        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());

        string prefix_print[] = {"             ------\n",
                                 " 0           |",
                                 "        ----------------\n",
                                 " 1      |",
                                 "   --------------------------\n",
                                 " 2 |",
                                 "   --------------------------\n"};
        cout << "\n  ";

        for (int j = 0; j < cols; ++j)
            cout << "    " << j;
        cout << '\n';
        for (int i = 0; i < rows; i++)
        {
            cout << prefix_print[i * 2];
            cout << prefix_print[i * 2 + 1];

            for (int j = 0; j < cols; j++)
            {
                if (matrix[i][j] != '#')
                    cout << "  " << matrix[i][j] << " |";
            }
            cout << '\n';
        }
        cout << prefix_print[6];
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player)
    {
        int x, y;
        std::cout << "\n"
                  << player.get_name() << " (" << player.get_symbol() << "), enter x (0 to 2) and y (0 to 4): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers, x (0 to 2 if it in the board) and y (0 to 4): ";
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};
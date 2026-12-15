#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

class DiamondXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

    enum class XOMatchType { Horizontal, Vertical, MainDiagonal, OtherDiagonal, None };
    
    const bool isCorrectMatches(XOMatchType matchThree, XOMatchType matchFour) const 
    {
        return (matchThree != matchFour) && (matchFour != XOMatchType::None) && (matchThree != XOMatchType::None);
    }

public: 
    DiamondXOBoard()
        : bgf::Board<char>(7, 7, ' ')
    {
    }

    static bool checkDiamondBoundaries(const int x, const int y)
    {
        if ((y == 0) || (y == 6))
            return x == 3;

        else if ((y == 1) || (y == 5))
            return (x == 2) || (x == 3) || (x == 4);

        else if ((y == 2) || (y == 4))
            return (x == 1) || (x == 2) || (x == 3) || (x == 4) || (x == 5);

        else if (y == 3)
            return (x == 0) || (x == 1) || (x == 2) || (x == 3) || (x == 4) || (x == 5) || (x == 6);

        else
            return false;
    }

    bool update_board(const bgf::Move<char>& move) override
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

    std::vector<std::vector<char>> get_display_matrix() const override
    {
        std::vector<std::vector<char>> display = board;

        for (int x = 0; x < 7; x++)
        {
            for (int y = 0; y < 7; y++)
            {
                if (!checkDiamondBoundaries(x, y))
                    display[x][y] = '#';
            }
        }

        return display;
    }

    bool is_win(const bgf::Player<char>& player) const override
    {
        char s = player.get_symbol();

        XOMatchType matchFour = XOMatchType::None;
        XOMatchType matchThree = XOMatchType::None;

        //=======================================================ALGORITHM ELABORATION========================================================

        // As the window size for a match of 4 is starts from y and ends with y+3, or x and X+3 vertically, and after properly determining the
        // correct window boundaries in checkDiamondBoundaries, we can go along the whole 7*7 matrix. We initially check if whatever spot we're
        // on is a valid place in the diamond or not, and then check if the boundaries of the window even exist or not, because if so, we do scan
        // all its blocks looking for a match. We keep doing this till we've window-slided over the diamond's BOUNDARIES thoroughly to check for 
        // matches

        for (int x = 0; x < 7; x++)
        {
            for (int y = 0; y < 7; y++)
            {
                if (!checkDiamondBoundaries(x, y))
                    continue;

                if (checkDiamondBoundaries(x, y + 3) &&
                    board[x][y] == s && board[x][y + 1] == s &&
                    board[x][y + 2] == s && board[x][y + 3] == s)
                    matchFour = XOMatchType::Horizontal;

                if (checkDiamondBoundaries(x + 3, y) &&
                    board[x][y] == s && board[x + 1][y] == s &&
                    board[x + 2][y] == s && board[x + 3][y] == s)
                    matchFour = XOMatchType::Vertical;
            }
        }

        // We do the exact same thing here, but our window isn't a sliding window, but instead of that a full window consisting of 4 blocks.
        // So along the diagonals of the 5*5 grid from the 7*7 matrix, you'd be seeing a window of 4 blocks that you can visually move along
        // the 5*5 grid to see all the possibities of that match of 4 happening diagonally either on one side or the other (VISUALIZE PLS).
        // So to detect a start of a diagonal, we need to check if a full diagonal exists on correct bounds or not from where we're starting.
        // Thus, we logically move 3 Xs and 3 Ys to form a window of 3 diagonally and then check. We keep doing this and if you visualize on
        // a 5*5 grid, I'd point to all the potential diagonals in either way and what happens and how the code reaches or moves along the 
        // whole grid to scan all the diagonals. 

        for (int x = 0; x < 7; x++)
        {
            for (int y = 0; y < 7; y++)
            {
                if (!checkDiamondBoundaries(x, y))
                    continue;

                if (checkDiamondBoundaries(x + 3, y + 3) &&
                    board[x][y] == s && board[x + 1][y + 1] == s &&
                    board[x + 2][y + 2] == s && board[x + 3][y + 3] == s)
                    matchFour = XOMatchType::MainDiagonal;

                // Subtract 3 from y instead of adding to go in the other side diagonally
                if (checkDiamondBoundaries(x + 3, y - 3) &&
                    board[x][y] == s && board[x + 1][y - 1] == s &&
                    board[x + 2][y - 2] == s && board[x + 3][y - 3] == s)
                    matchFour = XOMatchType::OtherDiagonal;
            }
        }

        // At this point, we start scanning for matches of 3 and do literally the exact same thing but with just more sliding windows
        // and possibilities. So we're just looking in more places and more widely. We also trigger early exit once a match of 3 is 
        // found with a match of 4.


        for (int x = 0; x < 7; x++)
        {
            for (int y = 0; y < 7; y++)
            {
                if (!checkDiamondBoundaries(x, y))
                    continue;

                if (checkDiamondBoundaries(x, y + 2) &&
                    board[x][y] == s && board[x][y + 1] == s && board[x][y + 2] == s)
                {
                    matchThree = XOMatchType::Horizontal;

                    if (isCorrectMatches(matchThree, matchFour))
                        return true;
                }

                if (checkDiamondBoundaries(x + 2, y) &&
                    board[x][y] == s && board[x + 1][y] == s && board[x + 2][y] == s)
                {
                    matchThree = XOMatchType::Vertical;

                    if (isCorrectMatches(matchThree, matchFour))
                        return true;
                }
            }
        }

        for (int x = 0; x < 7; x++)
        {
            for (int y = 0; y < 7; y++)
            {
                if (!checkDiamondBoundaries(x, y))
                    continue;

                if (checkDiamondBoundaries(x + 2, y + 2) &&
                    board[x][y] == s && board[x + 1][y + 1] == s && board[x + 2][y + 2] == s)
                {
                    matchThree = XOMatchType::MainDiagonal;

                    if (isCorrectMatches(matchThree, matchFour))
                        return true;
                }

                if (checkDiamondBoundaries(x + 2, y - 2) &&
                    board[x][y] == s && board[x + 1][y - 1] == s && board[x + 2][y - 2] == s)
                {
                    matchThree = XOMatchType::OtherDiagonal;

                    if (isCorrectMatches(matchThree, matchFour))
                        return true;
                }
            }
        }

        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return (n_moves == 25) && !is_win(player);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override
    {
        vector<bgf::Move<char>> moves;
        moves.reserve(25 - n_moves);

        int x = 3;

        for (int y = 0; y < 7; y++)
        {
            // This step is always consistent whether you're going up or down or just staying as you're as if you're 
            // on the boundaries at y = 0 or y = 6
            if (board[x][y] == BLANK)
                moves.emplace_back(x, y, symbol);

            if ((y == 1) || (y == 5))
            {
                if (board[x - 1][y] == BLANK)
                    moves.emplace_back(x - 1, y, symbol);

                if (board[x + 1][y] == BLANK)
                    moves.emplace_back(x + 1, y, symbol);
            }
            else if ((y == 2) || (y == 4))
            {
                if (board[x - 1][y] == BLANK)
                    moves.emplace_back(x - 1, y, symbol);

                if (board[x + 1][y] == BLANK)
                    moves.emplace_back(x + 1, y, symbol);

                if (board[x - 2][y] == BLANK)
                    moves.emplace_back(x - 2, y, symbol);

                if (board[x + 2][y] == BLANK)
                    moves.emplace_back(x + 2, y, symbol);
            }
            else if (y == 3)
            {
                if (board[x - 1][y] == BLANK)
                    moves.emplace_back(x - 1, y, symbol);

                if (board[x + 1][y] == BLANK)
                    moves.emplace_back(x + 1, y, symbol);

                if (board[x - 2][y] == BLANK)
                    moves.emplace_back(x - 2, y, symbol);

                if (board[x + 2][y] == BLANK)
                    moves.emplace_back(x + 2, y, symbol);

                if (board[x - 3][y] == BLANK)
                    moves.emplace_back(x - 3, y, symbol);

                if (board[x + 3][y] == BLANK)
                    moves.emplace_back(x + 3, y, symbol);
            }
        }

        return moves;
    }
};

class DiamondXOConsoleUI : public bgf::ConsoleUI<char>
{
private:
    void clearStream()
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    void readCoordinates(int &x, int &y)
    {
        cin >> x >> y;
        while (cin.fail() || !DiamondXOBoard::checkDiamondBoundaries(x, y))
        {
            clearStream();
            cout << "\nPlease, merely use the slots you can see empty on the board!\n";
            cin >> x >> y;
        }
    }

public:
    DiamondXOConsoleUI()
        : bgf::ConsoleUI<char>(7)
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
                std::cout << "There is no smart AI player to play with in this game.\n";
                return std::make_shared<bgf::Player<char>>(
                    name,
                    symbol,
                    bgf::PlayerType::HUMAN
                );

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
        int x=2, y=0;

        std::cout << "\n" << player.get_name()
            << " (" << player.get_symbol()
            << "), enter x and y such that you commit to the available proper blocks you can see on the board ";

        readCoordinates(x, y);

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};

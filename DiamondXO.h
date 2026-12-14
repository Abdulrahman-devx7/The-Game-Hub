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

    enum class XOMatchType { Horizontal, Vertical, Diagonal, None };
    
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

    bool is_win(const bgf::Player<char>& player) const override
    {
        char s = player.get_symbol();

        XOMatchType matchFour = XOMatchType::None;
        XOMatchType matchThree = XOMatchType::None;

        // This if conditions before the loops are added so as not to loop against a correct existent match
        // for the 4 points has been found It's impossible to have a horizontal and vertical match of 4 
        // points in the same time, because bythe time you make a match of 4 points in a different 
        // direction, you'll have made a different match of 3


        for (int i = 0; i < 2; i++)
        {
            if (board[2][i] == s && board[2][1 + i] == s && board[2][2 + i] == s && board[2][3 + i] == s)
                matchFour = XOMatchType::Horizontal;

            else if (board[i][2] == s && board[i + 1][2] == s && board[i + 2][2] == s && board[3 + i][2] == s)
                matchFour = XOMatchType::Vertical;
        }

        // A sliding window over the two longest horizontal and vertical bars because a match of 3 could be there
        for (int i = 0; i < 3; i++)
        {
            if (board[2][i] == s && board[2][i + 1] == s && board[2][i + 2] == s)
                matchThree = XOMatchType::Horizontal;

            if (isCorrectMatches(matchThree, matchFour))
                return true;

            else if (board[i][2] == s && board[i + 1][2] == s && board[i + 2][2] == s)
                matchThree = XOMatchType::Vertical;

            if (isCorrectMatches(matchThree, matchFour))
                return true;

        }

        for (int i = 1; i < 4; ++i)
        {
            if ((board[i][1] == s && board[i][2] == s && board[i][3] == s))
                matchThree = XOMatchType::Horizontal;

            if (isCorrectMatches(matchThree, matchFour))
                return true;

            else if ((board[1][i] == s && board[2][i] == s && board[3][i] == s))
                matchThree = XOMatchType::Vertical;

            if (isCorrectMatches(matchThree, matchFour))
                return true;
        }

        for (int i = 0; i < 3; i++)
        {
            if ((board[0 + i][2 - i] == s && board[i + 1][3 - i] == s && board[i + 2][4 - i] == s) ||
                (board[0 + i][2 + i] == s && board[i + 1][1 + i] == s && board[i + 2][i] == s))
                matchThree = XOMatchType::Diagonal;
        }

        return (matchThree != matchFour) && (matchFour != XOMatchType::None) && (matchThree != XOMatchType::None);
    }

    bool is_draw(const bgf::Player<char>& player) const override
    {
        return (n_moves == 25) && !is_win(player);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override
    {
        vector<bgf::Move<char>> moves;
        moves.reserve(13 - n_moves);

        int x = 2;

        for (int y = 0; y < 5; y++)
        {
            // This step is always consistent whether you're going up or down or just staying as you're as if you're 
            // on the boundaries at y = 0 or y = 4
            if(board[x][y]==BLANK)
                moves.emplace_back(x, y, symbol);

            if ( (y == 1) || (y == 3) )
            {
                if(board[x-1][y] == BLANK)
                    moves.emplace_back(x - 1, y, symbol);

                if(board[x+1][y] == BLANK)
                    moves.emplace_back(x + 1, y, symbol);
            }
            else if (y == 2)
            {
                if (board[x-1][y] == BLANK)
                    moves.emplace_back(x - 1, y, symbol);

                if (board[x - 1][y] == BLANK)
                    moves.emplace_back(x + 1, y, symbol);

                if (board[x - 2][y] == BLANK)
                    moves.emplace_back(x - 2, y, symbol);

                if (board[x + 2][y] == BLANK)
                    moves.emplace_back(x + 2, y, symbol);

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
            cout << "\nPlease, stick to the provided formulas to play diamond XO properly\n";
            cin >> x >> y;
        }
    }

public:
    DiamondXOConsoleUI()
        : bgf::ConsoleUI<char>(5)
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
            << "), In order to use a valid entry in diamond XO, use these formulas to follow the 5*5 diamond shape:\n"
            << "If y=0 or y=4, x=2 only\nIf y=1 or y=3, x=2(+-)1 or x=2\nIf y=2, x=2(+-)2 or x=2(+-)1 or x=2\n\n";

        readCoordinates(x, y);

        return bgf::Move<char>(x, y, player.get_symbol());
    }
};

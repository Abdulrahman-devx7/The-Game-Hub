#pragma once
#include "BoardGame_Framework.h"
#include <iostream>

class SUSBoard : public bgf::Board<char> {
private:
    int score_S = 0;
    int score_U = 0;

    int count_sus() const {
        int total = 0;
    
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') total++;
            if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') total++;
        }
        
        if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') total++;
        if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') total++;

        return total;
    }

public:
    SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

    bool update_board(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != ' ')
            return false;

        int before = count_sus();
        board[x][y] = sym;
        n_moves++;
        int after = count_sus();

        int gained = after - before;
        if (sym == 'S') score_S += gained;
        else if (sym == 'U') score_U += gained;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        if (n_moves < 9) return false;

        if (player.get_symbol() == 'S') return score_S > score_U;
        if (player.get_symbol() == 'U') return score_U > score_S;
        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override {
        return (n_moves == 9 && score_S == score_U);
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        std::string name1, name2;
        int type1, type2;

        std::cout << "Enter Player 1 (S) name: ";
        std::cin >> name1;
        std::cout << "Choose type (1. Human, 2. Random AI): ";
        std::cin >> type1;

        std::cout << "Enter Player 2 (U) name: ";
        std::cin >> name2;
        std::cout << "Choose type (1. Human, 2. Random AI): ";
        std::cin >> type2;

        auto p1 = std::make_shared<bgf::Player<char>>(
            name1, 'S', (type1 == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN);
        auto p2 = std::make_shared<bgf::Player<char>>(
            name2, 'U', (type2 == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN);

        return { p1, p2 };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0-2): ";
        std::cin >> x >> y;
        return bgf::Move<char>(x, y, player.get_symbol());
    }
};
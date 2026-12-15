
#pragma once

#include "BoardGame_Framework.h"

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <memory>

class SUSBoard : public bgf::Board<char> {
private:
    int score_S = 0;
    int score_U = 0;

    int count_sus() const {
        int total = 0;

        for (int i = 0; i < 3; i++) {
            if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
                total++;

            if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
                total++;
        }

        if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
            total++;

        if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
            total++;

        return total;
    }

public:
    SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

    
    int get_score_S() const {
        return score_S;
    }

    int get_score_U() const {
        return score_U;
    }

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

        if (sym == 'S')
            score_S += gained;
        else if (sym == 'U')
            score_U += gained;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        if (n_moves < 9)
            return false;

        if (player.get_symbol() == 'S')
            return score_S > score_U;

        if (player.get_symbol() == 'U')
            return score_U > score_S;

        return false;
    }

    bool is_draw(const bgf::Player<char>& player) const override {
        return n_moves == 9 && score_S == score_U;
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ')
                    moves.emplace_back(i, j, symbol);
            }
        }

        return moves;
    }
};




class SUSAIPlayer : public bgf::Player<char> {
private:
    using BoardState = std::array<std::array<char, 3>, 3>;

    static constexpr int INF = 1000000;

    int count_sus(const BoardState& state) const {
        int total = 0;

        for (int i = 0; i < 3; i++) {
            if (state[i][0] == 'S' &&
                state[i][1] == 'U' &&
                state[i][2] == 'S')
                total++;

            if (state[0][i] == 'S' &&
                state[1][i] == 'U' &&
                state[2][i] == 'S')
                total++;
        }

        if (state[0][0] == 'S' &&
            state[1][1] == 'U' &&
            state[2][2] == 'S')
            total++;

        if (state[0][2] == 'S' &&
            state[1][1] == 'U' &&
            state[2][0] == 'S')
            total++;

        return total;
    }

    int evaluate(
        const BoardState& state,
        char aiSymbol,
        int scoreS,
        int scoreU,
        int moves
    ) const {
        if (moves == 9) {
            if (aiSymbol == 'S')
                return scoreS - scoreU;

            return scoreU - scoreS;
        }

        return 0;
    }

    int minimax(
        BoardState& state,
        char currentSymbol,
        char aiSymbol,
        int scoreS,
        int scoreU,
        int moves,
        int alpha,
        int beta
    ) const {
        if (moves == 9) {
            return evaluate(
                state, aiSymbol, scoreS, scoreU, moves
            );
        }

        bool maximizing = (currentSymbol == aiSymbol);

        int bestScore = maximizing ? -INF : INF;

        
        const int positions[9][2] = {
            {1, 1},
            {0, 0}, {0, 2}, {2, 0}, {2, 2},
            {0, 1}, {1, 0}, {1, 2}, {2, 1}
        };

        for (const auto& position : positions) {
            int x = position[0];
            int y = position[1];

            if (state[x][y] != ' ')
                continue;

            int before = count_sus(state);

            state[x][y] = currentSymbol;

            int after = count_sus(state);
            int gained = after - before;

            int nextScoreS = scoreS;
            int nextScoreU = scoreU;

            if (currentSymbol == 'S')
                nextScoreS += gained;
            else
                nextScoreU += gained;

            char nextSymbol =
                (currentSymbol == 'S') ? 'U' : 'S';

            int result = minimax(
                state,
                nextSymbol,
                aiSymbol,
                nextScoreS,
                nextScoreU,
                moves + 1,
                alpha,
                beta
            );

            state[x][y] = ' ';

            if (maximizing) {
                bestScore = std::max(bestScore, result);
                alpha = std::max(alpha, bestScore);
            }
            else {
                bestScore = std::min(bestScore, result);
                beta = std::min(beta, bestScore);
            }

            if (beta <= alpha)
                break;
        }

        return bestScore;
    }

public:
    SUSAIPlayer(
        const std::string& name,
        char symbol
    )
        : bgf::Player<char>(
            name,
            symbol,
            bgf::PlayerType::AI
        ) {
    }

    std::optional<bgf::Move<char>> choose_move() override {
        const auto* susBoard =
            dynamic_cast<const SUSBoard*>(this->get_board_ptr());

        if (!susBoard)
            return std::nullopt;

        const auto& original =
            susBoard->get_board_matrix();

        BoardState state{};

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                state[i][j] = original[i][j];
            }
        }

        char aiSymbol = this->get_symbol();

        int scoreS = susBoard->get_score_S();
        int scoreU = susBoard->get_score_U();
        int moves = susBoard->get_n_moves();

        int bestScore = -INF;
        int bestX = -1;
        int bestY = -1;

        const int positions[9][2] = {
            {1, 1},
            {0, 0}, {0, 2}, {2, 0}, {2, 2},
            {0, 1}, {1, 0}, {1, 2}, {2, 1}
        };

        for (const auto& position : positions) {
            int x = position[0];
            int y = position[1];

            if (state[x][y] != ' ')
                continue;

            int before = count_sus(state);

            state[x][y] = aiSymbol;

            int after = count_sus(state);
            int gained = after - before;

            int nextScoreS = scoreS;
            int nextScoreU = scoreU;

            if (aiSymbol == 'S')
                nextScoreS += gained;
            else
                nextScoreU += gained;

            char opponent =
                (aiSymbol == 'S') ? 'U' : 'S';

            int result = minimax(
                state,
                opponent,
                aiSymbol,
                nextScoreS,
                nextScoreU,
                moves + 1,
                -INF,
                INF
            );

            state[x][y] = ' ';

            if (result > bestScore) {
                bestScore = result;
                bestX = x;
                bestY = y;
            }
        }

        if (bestX == -1)
            return std::nullopt;

        return bgf::Move<char>(
            bestX,
            bestY,
            aiSymbol
        );
    }
};



class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override {

        std::string name1, name2;
        int type1, type2;

        std::cout << "Enter Player 1 (S) name: ";
        std::cin >> name1;

        std::cout
            << "Choose type (1. Human, 2. Random AI, 3. Smart AI): ";
        std::cin >> type1;

        std::cout << "Enter Player 2 (U) name: ";
        std::cin >> name2;

        std::cout
            << "Choose type (1. Human, 2. Random AI, 3. Smart AI): ";
        std::cin >> type2;

        auto createPlayer = [](
            const std::string& name,
            char symbol,
            int type
            ) -> std::shared_ptr<bgf::Player<char>> {

                if (type == 2) {
                    return std::make_shared<bgf::RandomPlayer<char>>(
                        name, symbol
                    );
                }

                if (type == 3) {
                    return std::make_shared<SUSAIPlayer>(
                        name, symbol
                    );
                }

                return std::make_shared<bgf::Player<char>>(
                    name,
                    symbol,
                    bgf::PlayerType::HUMAN
                );
            };

        auto p1 = createPlayer(name1, 'S', type1);
        auto p2 = createPlayer(name2, 'U', type2);

        return { p1, p2 };
    }

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override {

        int x, y;

        std::cout
            << player.get_name()
            << " (" << player.get_symbol()
            << ") enter row and col (0-2): ";

        std::cin >> x >> y;

        return bgf::Move<char>(
            x,
            y,
            player.get_symbol()
        );
    }
};

#pragma once

#include "BoardGame_Framework.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// ==================== InfinityXOBoard ====================
// Infinity Tic-Tac-Toe: the board is 3x3, but only the most recent 6 moves
// stay on the board. On every move past the sixth, the oldest piece disappears.
class InfinityXOBoard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    std::queue<bgf::Move<char>> existingMoves;

public:
    InfinityXOBoard()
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

        if (existingMoves.size() != 6)
        {
            existingMoves.push(move);
            board[x][y] = sym;
            ++n_moves;
        }
        else
        {
            board
                [existingMoves.front().get_x()]
                [existingMoves.front().get_y()] = BLANK;

            existingMoves.pop();
            existingMoves.push(move);
            board[x][y] = sym;
            --n_moves;
        }

        return true;
    }

    bool undo_move(const bgf::Move<char>& move) override
    {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] == BLANK)
        {
            return false;
        }

        board[x][y] = BLANK;
        --n_moves;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override
    {
        const char s = player.get_symbol();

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
        return n_moves == 9 && !is_win(player);
    }

    std::unique_ptr<bgf::Board<char>> clone() const override
    {
        return std::make_unique<InfinityXOBoard>(*this);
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

// ==================== InfinityXOMinimaxPlayer ====================

class InfinityXOMinimaxPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const
    {
        return (this->symbol == 'X') ? 'O' : 'X';
    }

    int minimax(
        bgf::Board<char>& sim_board,
        int depth,
        bool is_maximizing
    ) const
    {
        bgf::Player<char> self_probe(
            this->name,
            this->symbol,
            bgf::PlayerType::AI
        );

        bgf::Player<char> opp_probe(
            "Opponent",
            opponent_symbol(),
            bgf::PlayerType::HUMAN
        );

        if (sim_board.is_win(self_probe))
            return 10 - depth;

        if (sim_board.is_win(opp_probe))
            return depth - 10;

        if (sim_board.is_draw(self_probe))
            return 0;

        if (is_maximizing)
        {
            int best_score = std::numeric_limits<int>::min();

            for (const auto& move : sim_board.get_valid_moves(this->symbol))
            {
                sim_board.update_board(move);

                best_score = std::max(
                    best_score,
                    minimax(sim_board, depth + 1, false)
                );

                sim_board.undo_move(move);
            }

            return best_score;
        }
        else
        {
            int best_score = std::numeric_limits<int>::max();

            for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
            {
                sim_board.update_board(move);

                best_score = std::min(
                    best_score,
                    minimax(sim_board, depth + 1, true)
                );

                sim_board.undo_move(move);
            }

            return best_score;
        }
    }

public:
    InfinityXOMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
    {
    }

    std::optional<bgf::Move<char>> choose_move() override
    {
        const bgf::Board<char>* board = this->get_board_ptr();

        if (!board)
            return std::nullopt;

        std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

        if (!sim_board)
            return std::nullopt;

        std::vector<bgf::Move<char>> candidates =
            sim_board->get_valid_moves(this->symbol);

        if (candidates.empty())
            return std::nullopt;

        int best_score = std::numeric_limits<int>::min();

        std::optional<bgf::Move<char>> best_move = std::nullopt;

        for (const auto& move : candidates)
        {
            sim_board->update_board(move);

            int score = minimax(*sim_board, 0, false);

            sim_board->undo_move(move);

            if (score > best_score)
            {
                best_score = score;
                best_move = move;
            }
        }

        return best_move;
    }
};

// ==================== InfinityXOConsoleUI ====================

class InfinityXOConsoleUI : public bgf::ConsoleUI<char>
{
public:
    InfinityXOConsoleUI()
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
                return std::make_shared<InfinityXOMinimaxPlayer>(name, symbol);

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

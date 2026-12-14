#pragma once

#include "BoardGame_Framework.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

class FourInARowAIPlayer : public bgf::Player<char>
{
private:
    using BoardState = std::vector<std::vector<char>>;

    static constexpr int SEARCH_DEPTH = 6;
    static constexpr int WIN_SCORE = 1000000;

    char aiSymbol;
    char opponentSymbol;

    int find_drop_row(const BoardState& state, int col) const
    {
        for (int row = static_cast<int>(state.size()) - 1; row >= 0; --row)
        {
            if (state[row][col] == ' ')
                return row;
        }

        return -1;
    }

    std::vector<int> get_valid_columns(const BoardState& state) const
    {
        std::vector<int> columns;

        if (state.empty())
            return columns;

        int totalColumns = static_cast<int>(state[0].size());

        for (int col = 0; col < totalColumns; ++col)
        {
            if (state[0][col] == ' ')
                columns.push_back(col);
        }

        int center = totalColumns / 2;

        std::stable_sort(
            columns.begin(),
            columns.end(),
            [center](int a, int b)
            {
                return std::abs(a - center) < std::abs(b - center);
            }
        );

        return columns;
    }

    bool has_four(const BoardState& state, char symbol) const
    {
        int rows = static_cast<int>(state.size());

        if (rows == 0)
            return false;

        int cols = static_cast<int>(state[0].size());

        const int directions[4][2] =
        {
            {0, 1},
            {1, 0},
            {1, 1},
            {-1, 1}
        };

        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                if (state[r][c] != symbol)
                    continue;

                for (const auto& direction : directions)
                {
                    int count = 1;

                    for (int step = 1; step < 4; ++step)
                    {
                        int nr = r + direction[0] * step;
                        int nc = c + direction[1] * step;

                        if (nr < 0 || nr >= rows ||
                            nc < 0 || nc >= cols ||
                            state[nr][nc] != symbol)
                        {
                            break;
                        }

                        ++count;
                    }

                    if (count == 4)
                        return true;
                }
            }
        }

        return false;
    }

    int evaluate_window(
        const BoardState& state,
        int startRow,
        int startCol,
        int rowStep,
        int colStep
    ) const
    {
        int aiCount = 0;
        int opponentCount = 0;
        int emptyCount = 0;

        for (int i = 0; i < 4; ++i)
        {
            char cell = state[startRow + i * rowStep]
                             [startCol + i * colStep];

            if (cell == aiSymbol)
                ++aiCount;
            else if (cell == opponentSymbol)
                ++opponentCount;
            else if (cell == ' ')
                ++emptyCount;
        }

        if (aiCount == 4) return 100000;
        if (opponentCount == 4) return -100000;

        if (aiCount == 3 && emptyCount == 1) return 120;
        if (aiCount == 2 && emptyCount == 2) return 15;

        if (opponentCount == 3 && emptyCount == 1) return -180;
        if (opponentCount == 2 && emptyCount == 2) return -20;

        return 0;
    }

    int evaluate_board(const BoardState& state) const
    {
        int rows = static_cast<int>(state.size());

        if (rows == 0)
            return 0;

        int cols = static_cast<int>(state[0].size());
        int score = 0;

        
        int center = cols / 2;

        for (int r = 0; r < rows; ++r)
        {
            if (state[r][center] == aiSymbol)
                score += 6;
            else if (state[r][center] == opponentSymbol)
                score -= 6;
        }

        
        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c <= cols - 4; ++c)
            {
                score += evaluate_window(state, r, c, 0, 1);
            }
        }

       
        for (int r = 0; r <= rows - 4; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                score += evaluate_window(state, r, c, 1, 0);
            }
        }

        
        for (int r = 0; r <= rows - 4; ++r)
        {
            for (int c = 0; c <= cols - 4; ++c)
            {
                score += evaluate_window(state, r, c, 1, 1);
            }
        }

        for (int r = 3; r < rows; ++r)
        {
            for (int c = 0; c <= cols - 4; ++c)
            {
                score += evaluate_window(state, r, c, -1, 1);
            }
        }

        return score;
    }

    int minimax(
        BoardState& state,
        int depth,
        int alpha,
        int beta,
        char currentSymbol
    ) const
    {
        if (has_four(state, aiSymbol))
            return WIN_SCORE + depth;

        if (has_four(state, opponentSymbol))
            return -WIN_SCORE - depth;

        std::vector<int> validColumns = get_valid_columns(state);

        if (depth == 0 || validColumns.empty())
            return evaluate_board(state);

        bool maximizing = (currentSymbol == aiSymbol);

        if (maximizing)
        {
            int bestScore = std::numeric_limits<int>::min();

            for (int col : validColumns)
            {
                int row = find_drop_row(state, col);

                if (row == -1)
                    continue;

                state[row][col] = currentSymbol;

                int score = minimax(
                    state,
                    depth - 1,
                    alpha,
                    beta,
                    opponentSymbol
                );

                state[row][col] = ' ';

                bestScore = std::max(bestScore, score);
                alpha = std::max(alpha, bestScore);

                if (beta <= alpha)
                    break;
            }

            return bestScore;
        }
        else
        {
            int bestScore = std::numeric_limits<int>::max();

            for (int col : validColumns)
            {
                int row = find_drop_row(state, col);

                if (row == -1)
                    continue;

                state[row][col] = currentSymbol;

                int score = minimax(
                    state,
                    depth - 1,
                    alpha,
                    beta,
                    aiSymbol
                );

                state[row][col] = ' ';

                bestScore = std::min(bestScore, score);
                beta = std::min(beta, bestScore);

                if (beta <= alpha)
                    break;
            }

            return bestScore;
        }
    }

public:
    FourInARowAIPlayer(std::string name, char symbol)
        : bgf::Player<char>(
            name,
            symbol,
            bgf::PlayerType::AI
        ),
          aiSymbol(symbol),
          opponentSymbol(symbol == 'X' ? 'O' : 'X')
    {
    }

    std::optional<bgf::Move<char>> choose_move() override
    {
        const bgf::Board<char>* currentBoard = this->get_board_ptr();

        if (!currentBoard)
            return std::nullopt;

        BoardState state = currentBoard->get_board_matrix();

        std::vector<bgf::Move<char>> legalMoves =
            currentBoard->get_valid_moves(aiSymbol);

        if (legalMoves.empty())
            return std::nullopt;

        int bestScore = std::numeric_limits<int>::min();
        int bestColumn = -1;

        int alpha = std::numeric_limits<int>::min();
        int beta = std::numeric_limits<int>::max();

        for (int col : get_valid_columns(state))
        {
            int row = find_drop_row(state, col);

            if (row == -1)
                continue;

            state[row][col] = aiSymbol;

            int score = minimax(
                state,
                SEARCH_DEPTH - 1,
                alpha,
                beta,
                opponentSymbol
            );

            state[row][col] = ' ';

            if (score > bestScore)
            {
                bestScore = score;
                bestColumn = col;
            }

            alpha = std::max(alpha, bestScore);
        }

        if (bestColumn == -1)
            return std::nullopt;

        return bgf::Move<char>(0, bestColumn, aiSymbol);
    }
};

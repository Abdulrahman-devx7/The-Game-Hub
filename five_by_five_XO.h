#pragma once

#include <utility>

#include "BoardGame_Framework.h"

class five_by_fiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    mutable int x_counter;
    mutable int o_counter;
public:
    five_by_fiveBoard():Board(5, 5, BLANK) {
    }
    bool update_board(const bgf::Move<char> &move) override {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves > 23) {
            return false;
        }

        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool undo_move(const bgf::Move<char>& move) override {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] == BLANK) {
            return false;
        }

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }

    bool is_win(const bgf::Player<char> &player) const override {
        x_counter = 0;
        o_counter = 0;
        char s = player.get_symbol();

        // horizontal
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 'X' && board[i][j+1] == 'X' && board[i][j+2] == 'X') {
                    x_counter++;
                }
                else if (board[i][j] == 'O' && board[i][j+1] == 'O' && board[i][j+2] == 'O'){
                    o_counter++;
                }
            }
        }

        // vertical
        for (int j = 0; j < 5; j++) {
            for (int i = 0; i < 3; i++) {
                if (board[i][j] == 'X' && board[i+1][j] == 'X' && board[i+2][j] == 'X') {
                    x_counter++;
                }
                else if (board[i][j] == 'O' && board[i+1][j] == 'O' && board[i+2][j] == 'O'){
                    o_counter++;
                }
            }
        }

        // diagonal(-ve slope)
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 'X' && board[i+1][j+1] == 'X' && board[i+2][j+2] == 'X') {
                    x_counter++;
                }
                else if (board[i][j] == 'O' && board[i+1][j+1] == 'O' && board[i+2][j+2] == 'O'){
                    o_counter++;
                }
            }
        }

        // diagonal(+ve slope)
        for (int i = 0; i <= 2; i++) {
            for (int j = 4; j >= 2; j--) {
                if (board[i][j] == 'X' && board[i+1][j-1] == 'X' && board[i+2][j-2] == 'X') {
                    x_counter++;
                }
                else if (board[i][j] == 'O' && board[i+1][j-1] == 'O' && board[i+2][j-2] == 'O'){
                    o_counter++;
                }
            }
        }
        if (n_moves == 24) {
            return o_counter > x_counter;
        }
        return false;
    }

    bool is_lose(const bgf::Player<char> &player) const override {
        if (n_moves == 24 &&!is_win(player) && !is_draw(player)) {
            return true;
        }
        return false;
    }

    bool is_draw(const bgf::Player<char> &player) const override {
        if (n_moves == 24 && (x_counter == o_counter)) {
            return true;
        }
        return false;
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override  {
        std::vector<bgf::Move<char>> valid_moves;
        valid_moves.reserve(rows*columns - n_moves);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == BLANK) {
                    valid_moves.push_back(bgf::Move(i, j, symbol));
                }
            }
        }
        return valid_moves;
    }
};

class five_by_fiveRandomPlayer : public bgf::RandomPlayer<char> {
public:
    five_by_fiveRandomPlayer(std::string name, char symbol) : RandomPlayer<char>(std::move(name), symbol) {
    }
};

class five_by_fiveConsoleUI : public bgf::ConsoleUI<char> {
    void no_AI() {
        std::cout << "There is no AI player up till now, it will be ready soon.\n"
                "default: Random.\n\n";
    }
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override {
        auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label);
            switch (type) {
                case bgf::PlayerType::RANDOM:
                    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                case bgf::PlayerType::AI:
                    no_AI();
                    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
                default:
                    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };
        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')
        };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override {
        int x, y;
        std::cout << "\nPlayer " << player.get_name() << "(" << player.get_symbol()
        << ") enter position \n x, y : ";
        while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input, please enter a value between 0 & 4!\n";
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }
};

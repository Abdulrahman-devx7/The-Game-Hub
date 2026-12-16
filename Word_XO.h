#pragma once

#include <algorithm>
#include <fstream>
#include <unordered_set>
#include <utility>

#include "BoardGame_Framework.h"

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dic;
    void read_file() {
        std::ifstream file("dic.txt");
        if (!file.is_open()) {
            std::cout << "File not opened!";
            return;
        }
        std::string s;
        while (file >> s) {
            dic.insert(s);

        }
        file.close();
    }
public:
    WordBoard():Board(3, 3, BLANK) {
        read_file();
    }
    bool update_board(const bgf::Move<char> &move) override {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] != BLANK) {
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
        std::string word = "";

        // horizontal
        for (int i = 0; i < 3; i++) {
            word = {board[i][0], board[i][1], board[i][2]};
            if (dic.count(word) > 0) {
                return true;
            }
        }

        // vertical
        for (int j = 0; j < 3; j++) {
            word = {board[0][j], board[1][j], board[2][j]};
            if (dic.count(word) > 0) {
                return true;
            }
        }

        // diagonal (-ve slope)
        word = {board[0][0], board[1][1], board[2][2]};
        if (dic.count(word) > 0) {
            return true;
        }

        // diagonal (+ve slope)
        word = {board[0][2], board[1][1], board[2][0]};
        if (dic.count(word) > 0) {
            return true;
        }

        return false;
    }

    bool is_draw(const bgf::Player<char> &player) const override {
        if (n_moves == 9 && !is_win(player)) {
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

class WordRandomPlayer : public bgf::RandomPlayer<char> {
public:
    WordRandomPlayer(std::string name, char symbol):RandomPlayer(std::move(name), symbol) {
    }
    std::optional<bgf::Move<char>> choose_move() override
    {
        std::mt19937 rng{std::random_device{}()};
        const bgf::Board<char> *board = this->get_board_ptr();
        if (!board)
        {
            return std::nullopt;
        }

        int random_symbol = 'A' + rand() % 26;
        std::vector<bgf::Move<char>> moves = board->get_valid_moves(static_cast<char>(random_symbol));
        if (moves.empty())
        {
            return std::nullopt;
        }
        std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
        return moves[dist(rng)];
    }
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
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
                    return std::make_shared<WordRandomPlayer>(name, symbol);
                case bgf::PlayerType::AI:
                    no_AI();
                    return std::make_shared<WordRandomPlayer>(name, symbol);
                default:
                    return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
        };
        return {
            create_player("Player 1", '1'),
            create_player("Player 2", '2')
        };
    }

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override {
        int x, y;
        char l;
        std::cout << "\nPlayer " << player.get_name() << "(" << player.get_symbol()
        << ") enter position and letter \n x, y, letter: ";
        while (!(std::cin >> x >> y >> l) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(l)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input, please enter a value between 0 & 2! and a letter\n";
        }
        l = static_cast<char>(std::toupper(l));
        return bgf::Move<char>(x, y, l);
    }
};


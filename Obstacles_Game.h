#pragma once

#include "BoardGame_Framework.h"
#include <algorithm>
#include <cstdlib>

class ObstaclesBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    void add_obstacles();

public:
    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
    void no_AI();
public:
    ObstaclesConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

using namespace std;

inline ObstaclesBoard::ObstaclesBoard() : bgf::Board<char>(6, 6, ' ') {}

inline void ObstaclesBoard::add_obstacles() {
    auto empty_cells = get_valid_moves('#');

    int count = min(2, (int)empty_cells.size());

    for (int i = 0; i < count; i++) {
        int idx = rand() % empty_cells.size();

        int x = empty_cells[idx].get_x();
        int y = empty_cells[idx].get_y();

        board[x][y] = '#';

        empty_cells.erase(empty_cells.begin() + idx);
    }
}

inline bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    board[x][y] = move.get_symbol();
    n_moves++;

    if (n_moves % 2 == 0)
        add_obstacles();

    return true;
}

inline bool ObstaclesBoard::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();

    // horizontal
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s && board[i][j+3] == s) {
                return true;
            }
        }
    }

    // vertical
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 3; j++) {
            if (board [j][i] == s && board[j+1][i] == s && board[j+2][i] == s && board[j+3][i] ==s) {
                return true;
            }
        }
    }

    // diagonal (-ve slope)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board [i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s && board[i+3][j+3] ==s) {
                return true;
            }
        }
    }

    // diagonal (+ve slope)
    for (int i = 0; i < 3; i++) {
        for (int j = 5; j >= 3; j--) {
            if (board [i][j] == s && board[i+1][j-1] == s && board[i+2][j-2] == s && board[i+3][j-3] ==s) {
                return true;
            }
        }
    }
    return false;
}

inline bool ObstaclesBoard::is_draw(const bgf::Player<char> &player) const {
    if (n_moves == 18 && !is_win(player)) {
        return true;
    }
    return false;
}

inline vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

inline void ObstaclesConsoleUI::no_AI() {
    std::cout << "There is no AI player up till now, it will be ready soon.\n"
                "default: Random.\n\n";
}

inline std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                no_AI();
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            default:
                return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

inline std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    cout << "\nPlayer " << player.get_name() << "(" << player.get_symbol()
    << ") enter position \n x, y : ";
    while (!(cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "Invalid input, please enter a value between 0 & 5!\n";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

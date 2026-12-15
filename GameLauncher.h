 #pragma once

#include "BoardGame_Framework.h"
#include "IGame.h"

#include <memory>
#include <string>
#include <utility>

template <typename T, typename BoardT, typename UIT>
class GameLauncher : public IGame
{
private:
    std::string title;

public:
    GameLauncher(std::string title)
        : title(title)
    {
    }

    std::string get_name() const override
    {
        return title;
    }

    void execute() override
    {
        auto ui = std::make_shared<UIT>();
        auto board = std::make_shared<BoardT>();
        auto players = ui->setup_players();

        bgf::GameEngine<T> engine(board, players, ui);
        engine.run();
        ui->display_board_matrix(board->get_board_matrix());
    }
};

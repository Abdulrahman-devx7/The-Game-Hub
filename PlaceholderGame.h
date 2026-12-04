#pragma once

#include "IGame.h"

#include <iostream>
#include <string>
#include <utility>

class PlaceholderGame : public IGame
{
private:
    std::string title;

public:
    PlaceholderGame(std::string title)
        : title(title)
    {
    }

    std::string get_name() const override
    {
        return title;
    }

    void execute() override
    {
        std::cout << "\n'" << title << "' is not implemented yet. Stay tuned!\n";
    }
};

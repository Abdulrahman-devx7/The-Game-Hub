#pragma once

#include <string>

class IGame
{
public:
    virtual ~IGame() = default;
    virtual std::string get_name() const = 0;
    virtual void execute() = 0;
};

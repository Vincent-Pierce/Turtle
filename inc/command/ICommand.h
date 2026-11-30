#pragma once
#include "../Turtle/Turtle.h"

class ICommand
{
    public:
        virtual ~ICommand() = default;
        virtual void execute(Turtle& turtle) = 0;
};

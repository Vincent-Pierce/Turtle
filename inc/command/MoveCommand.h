#pragma once
#include "ICommand.h"

class MoveCommand : public ICommand
{
    public:
        MoveCommand(double steps) : steps(steps) {}
        void execute(Turtle& turtle) override
        {
            turtle.move(steps);
        }
    private:
        double steps;
};

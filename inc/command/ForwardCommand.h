#pragma once
#include "ICommand.h"

class ForwardCommand : public ICommand
{
    public:
        ForwardCommand(double steps) : steps(steps) {}
        void execute(Turtle& turtle) override
        {
            turtle.forward(steps);
        }
    private:
        double steps;
};

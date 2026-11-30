#pragma once
#include "ICommand.h"

class TurnCommand : public ICommand 
{
    public:
        TurnCommand(double angle) : angle(angle) {}
        void execute(Turtle& turtle) override
        {
            turtle.turn(angle);
        }
    private:
        double angle;
};

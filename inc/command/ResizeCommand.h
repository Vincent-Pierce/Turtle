#pragma once
#include "ICommand.h"

class ResizeCommand : public ICommand
{
    public:
        ResizeCommand(double scale) : scale(scale) {}
        void execute(Turtle& turtle) override
        {
            turtle.resize(scale);
        }
    private:
        double scale;
};

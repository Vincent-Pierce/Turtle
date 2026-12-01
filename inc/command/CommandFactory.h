#pragma once

#include <memory>
#include <stdexcept>
#include <string>

#include "ForwardCommand.h"
#include "ICommand.h"
#include "MoveCommand.h"
#include "ResizeCommand.h"
#include "TurnCommand.h"

class CommandFactory {
public:
    static std::unique_ptr<ICommand> factory_method(
        const std::string& command,
        double value)
    {
        if (command == "FORWARD") {
            return std::make_unique<ForwardCommand>(value);
        }
        if (command == "MOVE") {
            return std::make_unique<MoveCommand>(value);
        }
        if (command == "TURN") {
            constexpr double pi = 3.14159265358979323846;
            return std::make_unique<TurnCommand>(value * pi / 180.0);
        }
        if (command == "RESIZE" || command == "SCALE") {
            return std::make_unique<ResizeCommand>(value);
        }
        throw std::invalid_argument("Unknown command type: " + command);
    }
};

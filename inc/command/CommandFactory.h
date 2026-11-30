#pragma once
#include <memory>
#include <string>
#include "ICommand.h"

class CommandFactory {
    public:
        virtual std::unique_ptr<ICommand> factory_method(const std::string& line) = 0;
        
        void operation(const std::string& line, Turtle& turtle) {
            std::unique_ptr<ICommand> cmd = factory_method(line);
            if (cmd) {
                cmd->execute(turtle);
            }
        }
        
        virtual ~CommandFactory() = default;
};

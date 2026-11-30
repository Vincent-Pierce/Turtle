#pragma once
#include <string>
#include <fstream>
#include "ICommand.h"
#include "Node.h"

class Interpreter {
    public:
        Interpreter(const std::string& filepath) {}

        void interpret() {
            // TODO: Implement interpretation logic

            std::ifstream file(filepath);
            std::string line;
            std::getline(file, line, '\n');
            // TODO: Parse the vars line
            std::stringstream stream(line);

            std::string var;
            while(std::getline(stream, var, ',')) 
            {
                vars.push_back(std::stod(var));
            }   

            // TODO: Parse and execute the function line
            line = std::getline(file, line, '\n'); // func line does nothing but denote what shape is being drawn

            // TODO: Parse and execute the command line
            line = std::getline(file, line, '[');
            line = std::getline(file,line, ']');
            stream.str(line);
            std::string command;
            
            while(std::getline(stream, command, '\n'))
            {
                // TODO: Parse and execute the command
                if (command == "FORWARD") {
                    return std::make_unique<ForwardCommand>(val);
                } else if (command == "MOVE") {
                    return std::make_unique<MoveCommand>(val);
                } else if (command == "TURN") {
                    // Convert degrees to radians as selected by the user
                    const double PI = 3.14159265358979323846;
                    double rad = val * PI / 180.0;
                    return std::make_unique<TurnCommand>(rad);
                } else if (command == "RESIZE") {
                    return std::make_unique<ResizeCommand>(val);
                }

            return nullptr;
            }

        }
    private: 
        const std::string filepath;
        std::vector<double> vars; // [N, A, S]
        std::vector<ICommand*> commands;
};
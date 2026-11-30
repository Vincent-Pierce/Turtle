#pragma once

#include <algorithm>
#include <cctype>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "ForwardCommand.h"
#include "ICommand.h"
#include "MoveCommand.h"
#include "ResizeCommand.h"
#include "TurnCommand.h"

class CommandFactory {
public:
    static std::unique_ptr<ICommand> factory_method(
        const std::string& line,
        const std::unordered_map<std::string, double>& variables)
    {
        std::istringstream input(line);
        std::string command;
        input >> command;
        for (char& character : command) {
            character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
        }

        std::string expression;
        std::getline(input, expression);
        const auto first = expression.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            throw std::invalid_argument("Missing command argument: " + command);
        }
        expression = expression.substr(first);
        expression.erase(
            std::remove_if(expression.begin(), expression.end(), [](unsigned char character) {
                return std::isspace(character);
            }),
            expression.end());

        const double value = evaluate_expression(expression, variables);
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
        if (command == "RESIZE") {
            return std::make_unique<ResizeCommand>(value);
        }
        throw std::invalid_argument("Unknown command type: " + command);
    }

    static double evaluate_expression(
        const std::string& expression,
        const std::unordered_map<std::string, double>& variables)
    {
        if (expression.empty()) {
            throw std::invalid_argument("Empty expression");
        }

        int depth = 0;
        for (std::size_t i = expression.size(); i-- > 0;) {
            if (expression[i] == ')') {
                ++depth;
            } else if (expression[i] == '(') {
                --depth;
            } else if (depth == 0 && (expression[i] == '+' || expression[i] == '-') && i > 0) {
                return evaluate_expression(expression.substr(0, i), variables)
                    + (expression[i] == '+' ? 1.0 : -1.0)
                        * evaluate_expression(expression.substr(i + 1), variables);
            }
        }

        depth = 0;
        for (std::size_t i = expression.size(); i-- > 0;) {
            if (expression[i] == ')') {
                ++depth;
            } else if (expression[i] == '(') {
                --depth;
            } else if (depth == 0 && expression[i] == '/') {
                const double denominator = evaluate_expression(expression.substr(i + 1), variables);
                if (denominator == 0.0) {
                    throw std::invalid_argument("Division by zero in expression: " + expression);
                }
                return evaluate_expression(expression.substr(0, i), variables) / denominator;
            }
        }

        if (expression.front() == '(' && expression.back() == ')') {
            return evaluate_expression(expression.substr(1, expression.size() - 2), variables);
        }

        const auto variable = variables.find(expression);
        if (variable != variables.end()) {
            return variable->second;
        }

        std::size_t parsed = 0;
        const double value = std::stod(expression, &parsed);
        if (parsed != expression.size()) {
            throw std::invalid_argument("Invalid expression: " + expression);
        }
        return value;
    }
};

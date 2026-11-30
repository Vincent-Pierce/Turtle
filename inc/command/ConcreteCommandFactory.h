#pragma once
#include <memory>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <stdexcept>
#include <cmath>

#include "CommandFactory.h"
#include "ForwardCommand.h"
#include "MoveCommand.h"
#include "TurnCommand.h"
#include "ResizeCommand.h"

class ConcreteCommandFactory : public CommandFactory {
    public:
        ConcreteCommandFactory(const std::unordered_map<std::string, double>& vars) : variables(vars) {}

        std::unique_ptr<ICommand> factory_method(const std::string& line) override {
            std::string trimmed = trim(line);
            if (trimmed.empty()) return nullptr;

            std::stringstream ss(trimmed);
            std::string cmdName;
            ss >> cmdName;

            // Convert to uppercase
            std::transform(cmdName.begin(), cmdName.end(), cmdName.begin(), ::toupper);

            std::string expr;
            if (!(ss >> expr)) {
                return nullptr; // No argument provided
            }

            double val = evaluateExpression(expr);

            if (cmdName == "FORWARD") {
                return std::make_unique<ForwardCommand>(val);
            } else if (cmdName == "MOVE") {
                return std::make_unique<MoveCommand>(val);
            } else if (cmdName == "TURN") {
                // Convert degrees to radians as selected by the user
                const double PI = 3.14159265358979323846;
                double rad = val * PI / 180.0;
                return std::make_unique<TurnCommand>(rad);
            } else if (cmdName == "RESIZE") {
                return std::make_unique<ResizeCommand>(val);
            }

            return nullptr;
        }

    private:
        const std::unordered_map<std::string, double>& variables;

        std::string trim(const std::string& str) {
            size_t first = str.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) return "";
            size_t last = str.find_last_not_of(" \t\r\n");
            return str.substr(first, (last - first + 1));
        }

        double evaluateExpression(const std::string& expr) {
            // Check for subtraction (like LEVEL - 1)
            size_t minusIdx = expr.find('-');
            if (minusIdx != std::string::npos) {
                std::string left = expr.substr(0, minusIdx);
                std::string right = expr.substr(minusIdx + 1);
                return evaluateValue(left) - evaluateValue(right);
            }

            // Check for addition (like LEVEL + 1)
            size_t plusIdx = expr.find('+');
            if (plusIdx != std::string::npos) {
                std::string left = expr.substr(0, plusIdx);
                std::string right = expr.substr(plusIdx + 1);
                return evaluateValue(left) + evaluateValue(right);
            }

            // Check for division (like 720/N)
            size_t slashIdx = expr.find('/');
            if (slashIdx != std::string::npos) {
                std::string left = expr.substr(0, slashIdx);
                std::string right = expr.substr(slashIdx + 1);
                double rightVal = evaluateValue(right);
                if (rightVal == 0.0) {
                    throw std::runtime_error("Division by zero in expression: " + expr);
                }
                return evaluateValue(left) / rightVal;
            }

            return evaluateValue(expr);
        }

        double evaluateValue(const std::string& token) {
            std::string clean = trim(token);
            if (clean.empty()) return 0.0;

            // Check if it is a registered variable
            auto it = variables.find(clean);
            if (it != variables.end()) {
                return it->second;
            }

            // Try to parse as double literal
            try {
                return std::stod(clean);
            } catch (...) {
                // If it is an unmapped identifier, return 0.0 or throw
                return 0.0;
            }
        }
};

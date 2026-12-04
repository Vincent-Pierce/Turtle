#pragma once

#include <algorithm>
#include <cctype>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AstAssignment.h"
#include "AstBlock.h"
#include "AstCommand.h"
#include "AstNode.h"
#include "AstRepeat.h"
#include "Evaluator.h"

class Parser {
public:
    explicit Parser(const std::string& filepath) : filepath(filepath) {}

    std::unique_ptr<AstNode> parse() const
    {
        std::ifstream file(filepath);
        if (!file) {
            throw std::runtime_error("Unable to open turtle drawing file: " + filepath);
        }

        auto variables = std::make_shared<InterpreterVariables>();
        auto root = std::make_unique<AstBlock>();
        std::vector<AstBlock*> blocks{root.get()};
        std::string line;
        std::size_t lineNumber = 0;
        bool foundStatement = false;

        while (std::getline(file, line)) {
            ++lineNumber;
            line = trim(line);
            if (line.empty() || line.front() == '#') {
                continue;
            }
            foundStatement = true;

            if (line == "]") {
                if (blocks.size() == 1) {
                    throw parse_error(lineNumber, "Unexpected closing bracket");
                }
                blocks.pop_back();
                continue;
            }

            const std::string keyword = first_word(line);
            const std::string normalizedKeyword = uppercase(keyword);
            if (normalizedKeyword == "REPEAT") {
                std::string repeat = trim(line.substr(keyword.size()));
                if (repeat.empty() || repeat.back() != '[') {
                    throw parse_error(lineNumber, "Expected REPEAT count followed by '['");
                }
                repeat = trim(repeat.substr(0, repeat.size() - 1));
                if (repeat.empty()) {
                    throw parse_error(lineNumber, "Missing REPEAT count");
                }

                auto body = std::make_unique<AstBlock>();
                AstBlock* bodyPointer = body.get();
                blocks.back()->append(
                    std::make_unique<AstRepeat>(
                        repeat, std::move(body), variables, &Evaluator::evaluate_expression));
                blocks.push_back(bodyPointer);
                continue;
            }

            if (is_shape_header(normalizedKeyword)) {
                continue;
            }

            if (line.find('=') != std::string::npos) {
                append_assignments(line, lineNumber, variables, *blocks.back());
                continue;
            }

            if (!is_command(normalizedKeyword)) {
                throw parse_error(lineNumber, "Unknown statement: " + line);
            }
            const std::string expression = trim(line.substr(keyword.size()));
            if (expression.empty()) {
                throw parse_error(lineNumber, "Missing command argument: " + keyword);
            }

            blocks.back()->append(std::make_unique<AstCommand>(
                normalizedKeyword,
                expression,
                variables,
                &Evaluator::evaluate_expression));
        }

        if (file.bad()) {
            throw std::runtime_error("Failed while reading turtle drawing file: " + filepath);
        }
        if (!foundStatement) {
            throw std::runtime_error("Turtle drawing file is empty: " + filepath);
        }
        if (blocks.size() != 1) {
            throw parse_error(lineNumber, "Unterminated REPEAT block");
        }
        return root;
    }

private:
    const std::string filepath;

    static std::string trim(const std::string& value)
    {
        const auto first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return {};
        }
        const auto last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    static std::string first_word(const std::string& line)
    {
        const auto end = line.find_first_of(" \t\r\n");
        return line.substr(0, end);
    }

    static std::string uppercase(std::string value)
    {
        for (char& character : value) {
            character = static_cast<char>(
                std::toupper(static_cast<unsigned char>(character)));
        }
        return value;
    }

    static bool is_command(const std::string& keyword)
    {
        return keyword == "FORWARD" || keyword == "MOVE" || keyword == "TURN"
            || keyword == "SCALE" || keyword == "RESIZE";
    }

    static bool is_shape_header(const std::string& keyword)
    {
        return keyword == "POLYGON" || keyword == "STAR" || keyword == "SPIRAL";
    }

    static std::runtime_error parse_error(std::size_t lineNumber, const std::string& message)
    {
        return std::runtime_error(
            "Invalid turtle drawing file at line " + std::to_string(lineNumber)
            + ": " + message);
    }

    static void append_assignments(
        const std::string& line,
        std::size_t lineNumber,
        const std::shared_ptr<InterpreterVariables>& variables,
        AstBlock& block)
    {
        std::istringstream assignments(line);
        std::string assignment;
        while (std::getline(assignments, assignment, ',')) {
            assignment = trim(assignment);
            const auto equals = assignment.find('=');
            if (equals == std::string::npos) {
                throw parse_error(lineNumber, "Invalid variable assignment: " + assignment);
            }

            const std::string name = trim(assignment.substr(0, equals));
            const std::string expression = trim(assignment.substr(equals + 1));
            if (name.empty() || expression.empty()
                || !std::all_of(name.begin(), name.end(), [](unsigned char character) {
                    return std::isalnum(character) || character == '_';
                })) {
                throw parse_error(lineNumber, "Invalid variable assignment: " + assignment);
            }
            block.append(std::make_unique<AstAssignment>(
                name, expression, variables, &Evaluator::evaluate_expression));
        }
    }
};
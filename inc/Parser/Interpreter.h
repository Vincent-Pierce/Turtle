#pragma once

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iterator>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AstNode.h"

class Interpreter {
public:
    explicit Interpreter(const std::string& filepath) : filepath(filepath) {}

    static double evaluate_expression(
        const std::string& expression,
        const InterpreterVariables& variables)
    {
        if (expression.empty()) {
            throw std::invalid_argument("Empty expression");
        }
        std::string normalized;
        std::copy_if(expression.begin(), expression.end(), std::back_inserter(normalized),
            [](unsigned char character) { return !std::isspace(character); });
        if (normalized.empty()) {
            throw std::invalid_argument("Empty expression");
        }
        if (normalized != expression) {
            return evaluate_expression(normalized, variables);
        }

        int depth = 0;
        for (std::size_t i = expression.size(); i-- > 0;) {
            if (expression[i] == ')') {
                ++depth;
            } else if (expression[i] == '(') {
                --depth;
            } else if (depth == 0 && (expression[i] == '+' || expression[i] == '-')
                && i > 0 && expression[i - 1] != '+' && expression[i - 1] != '-'
                && expression[i - 1] != '*' && expression[i - 1] != '/') {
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
            } else if (depth == 0 && (expression[i] == '*' || expression[i] == '/')) {
                const double right = evaluate_expression(expression.substr(i + 1), variables);
                if (expression[i] == '/') {
                    if (right == 0.0) {
                        throw std::invalid_argument("Division by zero in expression: " + expression);
                    }
                    return evaluate_expression(expression.substr(0, i), variables) / right;
                }
                return evaluate_expression(expression.substr(0, i), variables) * right;
            }
        }

        if (expression.front() == '(' && expression.back() == ')') {
            return evaluate_expression(expression.substr(1, expression.size() - 2), variables);
        }

        for (const std::string function : {"SIN", "COS", "TAN"}) {
            if (expression.compare(0, function.size(), function) == 0
                && expression.size() > function.size() + 2
                && expression[function.size()] == '(' && expression.back() == ')') {
                const double degrees = evaluate_expression(
                    expression.substr(function.size() + 1,
                        expression.size() - function.size() - 2),
                    variables);
                constexpr double pi = 3.14159265358979323846;
                const double radians = degrees * pi / 180.0;
                if (function == "SIN") {
                    return std::sin(radians);
                }
                if (function == "COS") {
                    return std::cos(radians);
                }
                return std::tan(radians);
            }
        }

        const auto variable = variables.find(expression);
        if (variable != variables.end()) {
            return variable->second;
        }

        if (expression.front() == '+' || expression.front() == '-') {
            const double value = evaluate_expression(expression.substr(1), variables);
            return expression.front() == '-' ? -value : value;
        }

        std::size_t parsed = 0;
        const double value = std::stod(expression, &parsed);
        if (parsed != expression.size()) {
            throw std::invalid_argument("Invalid expression: " + expression);
        }
        return value;
    }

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
                        repeat, std::move(body), variables, &Interpreter::evaluate_expression));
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
                &Interpreter::evaluate_expression));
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

    void interpret(Turtle& turtle, const std::string& svgPath = {}) const
    {
        std::unique_ptr<AstNode> syntaxTree = parse();
        syntaxTree->execute(turtle);
        write_svg(turtle, svgPath.empty() ? default_svg_path() : svgPath);
    }

private:
    const std::string filepath;

    std::string default_svg_path() const
    {
        std::filesystem::path output(filepath);
        output.replace_extension(".svg");
        return output.string();
    }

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
                name, expression, variables, &Interpreter::evaluate_expression));
        }
    }

    static void write_svg(const Turtle& turtle, const std::string& path)
    {
        constexpr double canvasWidth = 800.0;
        constexpr double canvasHeight = 600.0;
        constexpr double margin = 24.0;
        const auto& segments = turtle.getSegments();

        double minX = 0.0;
        double maxX = 0.0;
        double minY = 0.0;
        double maxY = 0.0;
        if (!segments.empty()) {
            minX = maxX = segments.front().startX;
            minY = maxY = segments.front().startY;
        }
        for (const auto& segment : segments) {
            minX = std::min({minX, segment.startX, segment.endX});
            maxX = std::max({maxX, segment.startX, segment.endX});
            minY = std::min({minY, segment.startY, segment.endY});
            maxY = std::max({maxY, segment.startY, segment.endY});
        }

        const double rangeX = maxX - minX;
        const double rangeY = maxY - minY;
        const double scale = std::min(
            (canvasWidth - 2.0 * margin) / (rangeX > 0.0 ? rangeX : 1.0),
            (canvasHeight - 2.0 * margin) / (rangeY > 0.0 ? rangeY : 1.0));
        const double offsetX = (canvasWidth - rangeX * scale) / 2.0;
        const double offsetY = (canvasHeight - rangeY * scale) / 2.0;
        const auto canvasX = [&](double x) { return offsetX + (x - minX) * scale; };
        const auto canvasY = [&](double y) { return offsetY + (maxY - y) * scale; };

        std::ofstream output(path);
        if (!output) {
            throw std::runtime_error("Unable to create SVG plot: " + path);
        }
        output << std::fixed << std::setprecision(3)
               << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
               << "width=\"800\" height=\"600\" viewBox=\"0 0 800 600\">\n"
               << "  <rect width=\"800\" height=\"600\" fill=\"white\"/>\n"
               << "  <g fill=\"none\" stroke=\"#1769aa\" stroke-width=\"2\" "
               << "stroke-linecap=\"round\" stroke-linejoin=\"round\">\n";
        for (const auto& segment : segments) {
            output << "    <line x1=\"" << canvasX(segment.startX)
                   << "\" y1=\"" << canvasY(segment.startY)
                   << "\" x2=\"" << canvasX(segment.endX)
                   << "\" y2=\"" << canvasY(segment.endY) << "\"/>\n";
        }
        output << "  </g>\n</svg>\n";
        if (!output) {
            throw std::runtime_error("Failed while writing SVG plot: " + path);
        }
    }
};

#pragma once

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "CommandFactory.h"
#include "PolyNode.h"

class Interpreter {
public:
    explicit Interpreter(const std::string& filepath) : filepath(filepath) {}

    void interpret(Turtle& turtle, const std::string& svgPath = {}) const
    {
        std::ifstream file(filepath);
        if (!file) {
            throw std::runtime_error("Unable to open turtle drawing file: " + filepath);
        }

        std::unordered_map<std::string, double> variables;
        std::string line;
        if (!std::getline(file, line)) {
            throw std::runtime_error("Turtle drawing file is empty: " + filepath);
        }
        parse_variables(line, variables);

        std::vector<std::string> statements;
        bool foundRepeatBlock = false;
        while (std::getline(file, line)) {
            if (is_supported_shape_header(line, variables)) {
                if (!std::getline(file, line) || !is_repeat_header(line)) {
                    throw std::runtime_error("Expected a REPEAT block in: " + filepath);
                }
                statements.push_back(line);
                foundRepeatBlock = true;
                break;
            }
            if (is_repeat_header(line)) {
                statements.push_back(line);
                foundRepeatBlock = true;
                break;
            }
            parse_variables(line, variables);
        }
        if (!foundRepeatBlock) {
            throw std::runtime_error(
                "Expected variable declarations followed by a supported shape or REPEAT block in: "
                + filepath);
        }

        while (std::getline(file, line)) {
            statements.push_back(line);
        }
        execute_statements(statements, 0, statements.size(), turtle, variables);
        write_svg(turtle, svgPath.empty() ? default_svg_path() : svgPath);
    }

private:
    const std::string filepath;

    static void execute_statements(
        const std::vector<std::string>& statements,
        std::size_t begin,
        std::size_t end,
        Turtle& turtle,
        std::unordered_map<std::string, double>& variables)
    {
        std::size_t index = begin;
        while (index < end) {
            const std::string statement = trim(statements[index]);
            if (statement.empty()) {
                ++index;
                continue;
            }
            if (statement == "]") {
                throw std::runtime_error("Unexpected closing bracket in repeat block");
            }

            if (is_repeat_header(statement)) {
                std::istringstream header(statement);
                std::string keyword;
                std::string countExpression;
                std::string openingBracket;
                std::string trailing;
                if (!(header >> keyword >> countExpression >> openingBracket)
                    || keyword != "REPEAT" || openingBracket != "["
                    || (header >> trailing)) {
                    throw std::runtime_error("Invalid REPEAT block header: " + statement);
                }

                const double count = CommandFactory::evaluate_expression(countExpression, variables);
                if (count < 1.0 || std::floor(count) != count
                    || static_cast<long double>(count)
                        > static_cast<long double>(std::numeric_limits<std::size_t>::max())) {
                    throw std::runtime_error("REPEAT count must be a positive integer");
                }

                const std::size_t bodyStart = index + 1;
                std::size_t depth = 1;
                std::size_t closing = bodyStart;
                for (; closing < end; ++closing) {
                    const std::string nested = trim(statements[closing]);
                    if (is_repeat_header(nested)) {
                        ++depth;
                    } else if (nested == "]" && --depth == 0) {
                        break;
                    }
                }
                if (closing == end) {
                    throw std::runtime_error("Unterminated REPEAT block");
                }

                const auto repeatCount = static_cast<std::size_t>(count);
                for (std::size_t iteration = 0; iteration < repeatCount; ++iteration) {
                    execute_statements(statements, bodyStart, closing, turtle, variables);
                }
                index = closing + 1;
                continue;
            }

            const auto equals = statement.find('=');
            if (equals != std::string::npos) {
                const std::string name = trim(statement.substr(0, equals));
                const std::string expression = trim(statement.substr(equals + 1));
                if (name.empty() || expression.empty()
                    || !std::all_of(name.begin(), name.end(), [](unsigned char character) {
                        return std::isalnum(character) || character == '_';
                    })) {
                    throw std::runtime_error("Invalid variable assignment: " + statement);
                }
                variables[name] = CommandFactory::evaluate_expression(expression, variables);
            } else {
                CommandFactory::factory_method(statement, variables)->execute(turtle);
            }
            ++index;
        }
    }

    std::string default_svg_path() const
    {
        std::filesystem::path output(filepath);
        output.replace_extension(".svg");
        return output.string();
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

    static std::string trim(const std::string& value)
    {
        const auto first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return {};
        }
        const auto last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    static void parse_variables(
        const std::string& line,
        std::unordered_map<std::string, double>& variables)
    {
        std::istringstream assignments(line);
        std::string assignment;
        while (std::getline(assignments, assignment, ',')) {
            const auto equals = assignment.find('=');
            if (equals == std::string::npos) {
                throw std::runtime_error("Invalid variable declaration: " + assignment);
            }
            const std::string name = trim(assignment.substr(0, equals));
            const std::string expression = trim(assignment.substr(equals + 1));
            if (name.empty() || expression.empty()) {
                throw std::runtime_error("Invalid variable declaration: " + assignment);
            }
            variables[name] = CommandFactory::evaluate_expression(expression, variables);
        }
    }

    static bool is_supported_shape_header(
        const std::string& line,
        const std::unordered_map<std::string, double>& variables)
    {
        std::istringstream header(trim(line));
        std::string shape;
        std::string expressions;
        if (!(header >> shape)
            || (shape != "POLYGON" && shape != "STAR" && shape != "SPIRAL")) {
            return false;
        }
        std::getline(header, expressions);
        std::istringstream expressionList(expressions);
        std::string expression;
        bool foundExpression = false;
        while (std::getline(expressionList, expression, ',')) {
            expression = trim(expression);
            if (expression.empty()
                || CommandFactory::evaluate_expression(expression, variables) <= 0.0) {
                return false;
            }
            foundExpression = true;
        }
        return foundExpression;
    }

    static bool is_repeat_header(const std::string& line)
    {
        std::istringstream header(trim(line));
        std::string keyword;
        header >> keyword;
        return keyword == "REPEAT";
    }
};

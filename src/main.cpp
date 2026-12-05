#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "CLI11_framework/CLI11.hpp"
#include "Parsing/AstDistanceVisitor.h"
#include "Parsing/Canvas.h"
#include "Parsing/Interpreter.h"
#include "Turtle/Turtle.h"

int main(int argc, char* argv[])
{
    CLI::App app{"Execute a Turtle Graphics program"};
    std::string inputFile;
    std::string outputFile;
    bool showDistance = false;
    bool step = false;

    app.add_option("input", inputFile, "Turtle Graphics program file")
        ->required()
        ->check(CLI::ExistingFile);
    CLI::Option* distanceOption = app.add_flag(
        "--distance", showDistance,
        "Print the total turtle travel distance");
    CLI::Option* stepOption = app.add_flag(
        "--step", step,
        "Step through the drawing one command at a time");
    distanceOption->excludes(stepOption);
    stepOption->excludes(distanceOption);
    app.add_option("-o,--output", outputFile,
                   "SVG output path (default: assets/<input-name>.svg)");

    try {
        argv = app.ensure_utf8(argv);
        app.parse(argc, argv);

        const Interpreter interpreter(inputFile);

        if (showDistance) {
            Turtle turtle;
            auto syntaxTree = interpreter.parse();
            AstDistanceVisitor visitor(turtle);
            visitor.run(*syntaxTree);
            std::cout << visitor.getTotalDistance() << '\n';
            return 0;
        }

        Turtle turtle;
        if (step) {
            auto visitor = interpreter.run(turtle);
            const std::string resolvedOutput =
                outputFile.empty() ? interpreter.default_svg_path() : outputFile;

            visitor.rewind();
            for (std::size_t index = 0;
                 index < visitor.getStepCount();
                 ++index) {
                const std::size_t previousSegmentCount = turtle.getSegments().size();
                if (!visitor.stepForward()) {
                    break;
                }

                if (turtle.getSegments().size() == previousSegmentCount) {
                    continue;
                }

                Canvas::draw(turtle, resolvedOutput);
                std::cout << "Drew a line. Enter any keystroke, then press Enter "
                             "for the next line: "
                          << std::flush;
                std::string input;
                if (!std::getline(std::cin, input)) {
                    break;
                }
            }
            std::cout << "Generated " << resolvedOutput << '\n';
        } else {
            interpreter.interpret(turtle, outputFile);
            const std::filesystem::path outputPath =
                outputFile.empty()
                    ? std::filesystem::path(interpreter.default_svg_path())
                    : std::filesystem::path(outputFile);
            std::cout << "Generated " << outputPath.string() << '\n';
        }
    } catch (const CLI::ParseError& error) {
        return app.exit(error);
    } catch (const std::exception& error) {
        std::cerr << "turtle_interpreter: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

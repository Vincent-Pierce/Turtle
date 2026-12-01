#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "Parser/Interpreter.h"
#include "Turtle/Turtle.h"

int main(int argc, char* argv[])
{
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: turtle_interpreter <input-file> [output.svg]\n";
        return 2;
    }

    try {
        const std::filesystem::path inputPath(argv[1]);
        Turtle turtle;
        const Interpreter interpreter(inputPath.string());

        if (argc == 3) {
            interpreter.interpret(turtle, argv[2]);
        } else {
            interpreter.interpret(turtle);
        }

        std::filesystem::path outputPath =
            argc == 3 ? std::filesystem::path(argv[2]) : inputPath;
        if (argc != 3) {
            outputPath.replace_extension(".svg");
        }
        std::cout << "Generated " << outputPath.string() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "turtle_interpreter: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

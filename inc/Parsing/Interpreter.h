#pragma once

#include <filesystem>
#include <memory>
#include <string>

#include "Canvas.h"
#include "Client.h"
#include "Evaluator.h"
#include "Parser.h"

class Interpreter {
public:
	explicit Interpreter(const std::string& filepath) : filepath(filepath) {}

	static double evaluate_expression(
		const std::string& expression,
		const InterpreterVariables& variables)
	{
		return Evaluator::evaluate_expression(expression, variables);
	}

	std::unique_ptr<AstNode> parse() const
	{
		return Parser(filepath).parse();
	}

	void interpret(Turtle& turtle, const std::string& svgPath = {}) const
	{
		auto syntaxTree = parse();
		Client().run(*syntaxTree, turtle);
		Canvas::draw(turtle, svgPath.empty() ? default_svg_path() : svgPath);
	}

	AstExecutionVisitor run(Turtle& turtle) const
	{
		auto syntaxTree = parse();
		return Client().run(*syntaxTree, turtle);
	}

	std::string default_svg_path() const
	{
		const std::filesystem::path input(filepath);
		const std::filesystem::path directory =
			input.parent_path().empty() ? std::filesystem::path(".") : input.parent_path();
		return (directory / "assets" / (input.stem().string() + ".svg")).string();
	}

private:
	const std::string filepath;
};

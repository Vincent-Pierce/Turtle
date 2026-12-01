#pragma once

#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "CommandFactory.h"

// Composite Design pattern

using InterpreterVariables = std::unordered_map<std::string, double>;
using ExpressionEvaluator = double (*)(
    const std::string&,
    const InterpreterVariables&);

class AstNode {
public:
    virtual ~AstNode() = default;
    virtual void execute(Turtle& turtle) const = 0;
};

class AstBlock final : public AstNode {
public:
    void append(std::unique_ptr<AstNode> statement)
    {
        statements.push_back(std::move(statement));
    }

    void execute(Turtle& turtle) const override
    {
        for (const auto& statement : statements) {
            statement->execute(turtle);
        }
    }

    const std::vector<std::unique_ptr<AstNode>>& getStatements() const
    {
        return statements;
    }

private:
    std::vector<std::unique_ptr<AstNode>> statements;
};

class AstCommand final : public AstNode {
public:
    AstCommand(
        std::string commandType,
        std::string expression,
        std::shared_ptr<InterpreterVariables> variables,
        ExpressionEvaluator evaluate)
        : commandType(std::move(commandType)),
          expression(std::move(expression)),
          variables(std::move(variables)),
          evaluate(evaluate) {}

    void execute(Turtle& turtle) const override
    {
        CommandFactory::factory_method(commandType, evaluate(expression, *variables))
            ->execute(turtle);
    }

private:
    std::string commandType;
    std::string expression;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

class AstAssignment final : public AstNode {
public:
    AstAssignment(
        std::string name,
        std::string expression,
        std::shared_ptr<InterpreterVariables> variables,
        ExpressionEvaluator evaluate)
        : name(std::move(name)),
          expression(std::move(expression)),
          variables(std::move(variables)),
          evaluate(evaluate) {}

    void execute(Turtle&) const override
    {
        (*variables)[name] = evaluate(expression, *variables);
    }

private:
    std::string name;
    std::string expression;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

class AstRepeat final : public AstNode {
public:
    AstRepeat(
        std::string countExpression,
        std::unique_ptr<AstBlock> body,
        std::shared_ptr<InterpreterVariables> variables,
        ExpressionEvaluator evaluate)
        : countExpression(std::move(countExpression)),
          body(std::move(body)),
          variables(std::move(variables)),
          evaluate(evaluate) {}

    void execute(Turtle& turtle) const override
    {
        const double count = evaluate(countExpression, *variables);
        if (!std::isfinite(count) || count < 1.0 || std::floor(count) != count
            || static_cast<long double>(count)
                > static_cast<long double>(std::numeric_limits<std::size_t>::max())) {
            throw std::runtime_error("REPEAT count must be a positive integer");
        }

        for (std::size_t iteration = 0;
             iteration < static_cast<std::size_t>(count);
             ++iteration) {
            body->execute(turtle);
        }
    }

private:
    std::string countExpression;
    std::unique_ptr<AstBlock> body;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

#pragma once

#include <memory>
#include <string>
#include <utility>

#include "AstNode.h"
#include "CommandFactory.h"
#include "AstVisitor.h"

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

    void accept(AstVisitor& visitor) const override { visitor.visit(*this); }

    const std::string& getCommandType() const { return commandType; }
    const std::string& getExpression() const { return expression; }
    const InterpreterVariables& getVariables() const { return *variables; }
    ExpressionEvaluator getEvaluator() const { return evaluate; }

private:
    std::string commandType;
    std::string expression;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

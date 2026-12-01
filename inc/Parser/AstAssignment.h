#pragma once

#include <memory>
#include <string>
#include <utility>

#include "AstNode.h"
#include "AstVisitor.h"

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

    void accept(AstVisitor& visitor) const override { visitor.visit(*this); }

    const std::string& getName() const { return name; }
    const std::string& getExpression() const { return expression; }
    const InterpreterVariables& getVariables() const { return *variables; }
    InterpreterVariables& getMutableVariables() const { return *variables; }
    ExpressionEvaluator getEvaluator() const { return evaluate; }

private:
    std::string name;
    std::string expression;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

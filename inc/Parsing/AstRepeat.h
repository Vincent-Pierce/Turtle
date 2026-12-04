#pragma once

#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "AstBlock.h"
#include "AstVisitor.h"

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

    void accept(AstVisitor& visitor) const override { visitor.visit(*this); }

    const std::string& getCountExpression() const { return countExpression; }
    const AstBlock& getBody() const { return *body; }
    const InterpreterVariables& getVariables() const { return *variables; }
    ExpressionEvaluator getEvaluator() const { return evaluate; }

private:
    std::string countExpression;
    std::unique_ptr<AstBlock> body;
    std::shared_ptr<InterpreterVariables> variables;
    ExpressionEvaluator evaluate;
};

#pragma once

#include <string>
#include <unordered_map>

#include "Turtle/Turtle.h"

using InterpreterVariables = std::unordered_map<std::string, double>;
using ExpressionEvaluator = double (*)(
    const std::string&,
    const InterpreterVariables&);

class AstVisitor;

class AstNode {
public:
    virtual ~AstNode() = default;
    virtual void accept(AstVisitor& visitor) const = 0;
};

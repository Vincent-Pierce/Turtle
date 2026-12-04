#pragma once

#include "AstExecutionVisitor.h"

class Client {
public:
    AstExecutionVisitor run(const AstNode& syntaxTree, Turtle& turtle) const
    {
        AstExecutionVisitor visitor(turtle);
        visitor.run(syntaxTree);
        return visitor;
    }
};
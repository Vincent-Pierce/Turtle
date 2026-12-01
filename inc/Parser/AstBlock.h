#pragma once

#include <memory>
#include <vector>

#include "AstNode.h"
#include "AstVisitor.h"

class AstBlock final : public AstNode {
public:
    void append(std::unique_ptr<AstNode> statement)
    {
        statements.push_back(std::move(statement));
    }

    void accept(AstVisitor& visitor) const override { visitor.visit(*this); }

    const std::vector<std::unique_ptr<AstNode>>& getStatements() const
    {
        return statements;
    }

private:
    std::vector<std::unique_ptr<AstNode>> statements;
};

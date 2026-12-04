#pragma once

class AstAssignment;
class AstBlock;
class AstCommand;
class AstRepeat;

class AstVisitor {
public:
    virtual ~AstVisitor() = default;
    virtual void visit(const AstBlock& block) = 0;
    virtual void visit(const AstCommand& command) = 0;
    virtual void visit(const AstAssignment& assignment) = 0;
    virtual void visit(const AstRepeat& repeat) = 0;
};

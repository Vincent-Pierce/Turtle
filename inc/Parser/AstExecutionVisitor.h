#pragma once

#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

#include "AstAssignment.h"
#include "AstBlock.h"
#include "AstCommand.h"
#include "AstRepeat.h"
#include "AstVisitor.h"

class AstExecutionVisitor final : public AstVisitor {
public:
    explicit AstExecutionVisitor(Turtle& turtle) : turtle(turtle) {}

    void run(const AstNode& root)
    {
        history.clear();
        history.push_back(turtle.save());
        root.accept(*this);
        currentStep = history.size() - 1;
    }

    void visit(const AstBlock& block) override
    {
        for (const auto& statement : block.getStatements()) {
            statement->accept(*this);
        }
    }

    void visit(const AstCommand& command) override
    {
        CommandFactory::factory_method(
            command.getCommandType(),
            command.getEvaluator()(command.getExpression(), command.getVariables()))
            ->execute(turtle);
        history.push_back(turtle.save());
    }

    void visit(const AstAssignment& assignment) override
    {
        assignment.getMutableVariables()[assignment.getName()] =
            assignment.getEvaluator()(
                assignment.getExpression(),
                assignment.getVariables());
    }

    void visit(const AstRepeat& repeat) override
    {
        const double count = repeat.getEvaluator()(
            repeat.getCountExpression(),
            repeat.getVariables());
        if (!std::isfinite(count) || count < 1.0 || std::floor(count) != count
            || static_cast<long double>(count)
                > static_cast<long double>(std::numeric_limits<std::size_t>::max())) {
            throw std::runtime_error("REPEAT count must be a positive integer");
        }

        for (std::size_t iteration = 0;
             iteration < static_cast<std::size_t>(count);
             ++iteration) {
            repeat.getBody().accept(*this);
        }
    }

    bool stepForward()
    {
        if (currentStep + 1 >= history.size()) {
            return false;
        }
        turtle.restore(history[++currentStep]);
        return true;
    }

    bool stepBackward()
    {
        if (currentStep == 0) {
            return false;
        }
        turtle.restore(history[--currentStep]);
        return true;
    }

    void rewind()
    {
        if (history.empty()) {
            return;
        }
        currentStep = 0;
        turtle.restore(history[currentStep]);
    }

    std::size_t getCurrentStep() const { return currentStep; }
    std::size_t getStepCount() const { return history.empty() ? 0 : history.size() - 1; }
    const std::vector<Turtle::Memento>& getHistory() const { return history; }

private:
    Turtle& turtle;
    std::vector<Turtle::Memento> history;
    std::size_t currentStep = 0;
};

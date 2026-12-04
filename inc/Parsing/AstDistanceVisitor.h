#pragma once

#include <cstddef>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "AstAssignment.h"
#include "AstBlock.h"
#include "AstCommand.h"
#include "AstRepeat.h"
#include "AstVisitor.h"

class AstDistanceVisitor final : public AstVisitor {
public:
    explicit AstDistanceVisitor(const Turtle& turtle) : turtle(turtle) {}

    void run(const AstNode& root)
    {
        totalDistance = 0.0;
        directionX = turtle.getDirection().getXDelta();
        directionY = turtle.getDirection().getYDelta();
        root.accept(*this);
    }

    void visit(const AstBlock& block) override
    {
        for (const auto& statement : block.getStatements()) {
            statement->accept(*this);
        }
    }

    void visit(const AstCommand& command) override
    {
        const double value = command.getEvaluator()(
            command.getExpression(),
            command.getVariables());
        if (command.getCommandType() == "FORWARD"
            || command.getCommandType() == "MOVE") {
            if (value < 0.0) {
                throw std::invalid_argument("Steps must be positive");
            }
            totalDistance += std::hypot(directionX, directionY) * value;
        } else if (command.getCommandType() == "TURN") {
            constexpr double pi = 3.14159265358979323846;
            const double angle = value * pi / 180.0;
            const double newX = std::cos(angle) * directionX
                - std::sin(angle) * directionY;
            const double newY = std::sin(angle) * directionX
                + std::cos(angle) * directionY;
            directionX = newX;
            directionY = newY;
        } else if (command.getCommandType() == "RESIZE"
            || command.getCommandType() == "SCALE") {
            if (value <= 0.0) {
                throw std::invalid_argument("Scale must be positive");
            }
            directionX *= value;
            directionY *= value;
        } else {
            throw std::invalid_argument(
                "Unknown command type: " + command.getCommandType());
        }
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

    double getTotalDistance() const { return totalDistance; }

private:
    const Turtle& turtle;
    double directionX = 0.0;
    double directionY = 1.0;
    double totalDistance = 0.0;
};

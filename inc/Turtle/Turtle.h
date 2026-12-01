#pragma once
#include <cmath>
#include <stdexcept>
#include <vector>
#include "Position.h"
#include "Direction.h"
#include "Pen.h"

class Turtle
{
    public:
        struct Segment {
            double startX;
            double startY;
            double endX;
            double endY;
        };

        class Memento {
        private:
            friend class Turtle;

            Memento(
                const Position& position,
                const Direction& direction,
                const Pen& pen,
                const std::vector<Segment>& segments)
                : position(position),
                  direction(direction),
                  pen(pen),
                  segments(segments) {}

            Position position;
            Direction direction;
            Pen pen;
            std::vector<Segment> segments;
        };

        Turtle() : position(0.0, 0.0), direction(0.0, 1.0) {}
        Turtle(const Position& position, const Direction& direction) : position(position), direction(direction) {}

        void forward(double steps)
        {
            if (steps < 0.0) { // Contract: steps must be positive
                throw std::invalid_argument("Steps must be positive");
            }
            pen.down();
            const double startX = position.getX();
            const double startY = position.getY();
            position.setX(position.getX() + direction.getXDelta() * steps);
            position.setY(position.getY() + direction.getYDelta() * steps);
            segments.push_back({startX, startY, position.getX(), position.getY()});
        }

        void move(double steps)
        {
            if (steps < 0.0) { // Contract: steps must be positive
                throw std::invalid_argument("Steps must be positive");
            }
            pen.up();
            position.setX(position.getX() + direction.getXDelta() * steps);
            position.setY(position.getY() + direction.getYDelta() * steps);
        }

        void turn(double angle)
        {
            double current_x = direction.getXDelta();
            double current_y = direction.getYDelta();
            double new_x = std::cos(angle) * current_x - std::sin(angle) * current_y;
            double new_y = std::sin(angle) * current_x + std::cos(angle) * current_y;
            direction.setXDelta(new_x);
            direction.setYDelta(new_y);
        }

        void resize(double scale)
        {
            if (scale <= 0.0) { // Contract: scale must be positive
                throw std::invalid_argument("Scale must be positive");
            }
            direction.setXDelta(direction.getXDelta() * scale);
            direction.setYDelta(direction.getYDelta() * scale);
        }

        const Position& getPosition() const { return position; }
        const Direction& getDirection() const { return direction; }
        const Pen& getPen() const { return pen; }
        const std::vector<Segment>& getSegments() const { return segments; }
        Memento save() const { return Memento(position, direction, pen, segments); }
        void restore(const Memento& memento)
        {
            position = memento.position;
            direction = memento.direction;
            pen = memento.pen;
            segments = memento.segments;
        }

    private:
        Position position;
        Direction direction;
        Pen pen;
        std::vector<Segment> segments;
};

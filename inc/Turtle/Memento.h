#pragma once

#include <vector>

#include "Direction.h"
#include "Pen.h"
#include "Position.h"

class Turtle;

namespace turtle {

struct Segment {
    double startX;
    double startY;
    double endX;
    double endY;
};

class Memento {
private:
    friend class ::Turtle;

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

}

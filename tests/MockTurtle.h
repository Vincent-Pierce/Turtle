#pragma once

#include <gmock/gmock.h>

#include "Turtle/Turtle.h"

class MockTurtle : public Turtle {
public:
    using Memento = Turtle::Memento;

    MockTurtle()
    {
        ON_CALL(*this, forward(testing::_))
            .WillByDefault([this](double steps) { Turtle::forward(steps); });
        ON_CALL(*this, move(testing::_))
            .WillByDefault([this](double steps) { Turtle::move(steps); });
        ON_CALL(*this, turn(testing::_))
            .WillByDefault([this](double angle) { Turtle::turn(angle); });
        ON_CALL(*this, resize(testing::_))
            .WillByDefault([this](double scale) { Turtle::resize(scale); });
        ON_CALL(*this, save())
            .WillByDefault([this] { return Turtle::save(); });
        ON_CALL(*this, restore(testing::_))
            .WillByDefault([this](const Memento& memento) { Turtle::restore(memento); });
    }

    MOCK_METHOD(void, forward, (double steps), (override));
    MOCK_METHOD(void, move, (double steps), (override));
    MOCK_METHOD(void, turn, (double angle), (override));
    MOCK_METHOD(void, resize, (double scale), (override));
    MOCK_METHOD(Memento, save, (), (const, override));
    MOCK_METHOD(void, restore, (const Memento& memento), (override));
};
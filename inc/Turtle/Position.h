#pragma once

class Position
{
    public:
        Position() : x(0.0), y(0.0) {}
        Position(double x, double y) : x(x), y(y) {}

        double getX() const { return x; }
        double getY() const { return y; }

        void setX(double new_x) { x = new_x; }
        void setY(double new_y) { y = new_y; }

    private:
        double x;
        double y;
};

#pragma once

class Direction {
    public:
        Direction() : x_delta(0.0), y_delta(0.0) {}
        Direction(double x_delta, double y_delta) : x_delta(x_delta), y_delta(y_delta) {}

        double getXDelta() const { return x_delta; }
        double getYDelta() const { return y_delta; }

        void setXDelta(double new_x_delta) { x_delta = new_x_delta; }
        void setYDelta(double new_y_delta) { y_delta = new_y_delta; }

    private:
        double x_delta;
        double y_delta;
};

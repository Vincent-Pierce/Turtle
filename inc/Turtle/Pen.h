#pragma once

class Pen 
{
    public:
        Pen() : is_down(false) {}
        void down() { is_down = true; }
        void up() { is_down = false; }
        bool isDown() const { return is_down; }

    private:
        bool is_down;
};

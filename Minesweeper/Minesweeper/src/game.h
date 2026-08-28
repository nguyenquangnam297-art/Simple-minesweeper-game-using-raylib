#pragma once
#include "square.h"
#include "grid.h"

class Game
{
    public:
        Game();
        void Update();
        void Draw();
    private:
        Grid grid;
        Square square;
};
#pragma once
#include <vector>
#include "position.h"

class Square
{
    public:
        Square();
        void DrawState(Position pos, int cellState, int bombValue);
        Position getCellPosition(int x, int y);
        
    private:
        int cellSize;
        int rowOffset;
        int colOffset;
};
#include "square.h"
#include "colors.h"
#include <string>

Square::Square()
{
    cellSize = 25;
    rowOffset = 0;
    colOffset = 0;
}

void Square::DrawState(Position pos, int cellState, int bombValue)
{
    if(cellState == 0) // Hidden
    {
        DrawRectangle(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, gray);
        DrawRectangleLines(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, black);
    }
    else if(cellState == 1) // Revealed
    {
        DrawRectangle(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, lightGray);
        DrawRectangleLines(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, black);
        if(bombValue == -1)
        {
            DrawText("X", pos.collumn * cellSize + 15, pos.row * cellSize + 55, 20, red);
        }
        else if(bombValue > 0)
        {
            std::string bombText = std::to_string(bombValue);
            DrawText(bombText.c_str(), pos.collumn * cellSize + 15, pos.row * cellSize + 55, 20, black);
        }
    }
    else if(cellState == 2) // Flagged
    {
        DrawRectangle(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, gray);
        DrawRectangleLines(pos.collumn * cellSize + 10, pos.row * cellSize + 50, cellSize, cellSize, black);
        DrawText("F", pos.collumn * cellSize + 15, pos.row * cellSize + 55, 20, red);
    }
}

Position Square::getCellPosition(int x, int y){
    // This function will calculate the row and column offsets based on the x and y coordinates
    if(x >= 10 && x < 760 && y >= 50 && y < 450) // Check if click is within grid area
    {
        int col = (x - 10) / cellSize;
        int row = (y - 50) / cellSize;
        Position result(row, col);
        return result;
    }
    return Position(-1, -1); // Return invalid position if click is outside grid
}
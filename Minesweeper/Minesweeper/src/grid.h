#pragma once
#include <raylib.h>
#include "position.h"
#include "square.h"

class Grid
{
    public:
        Grid();
        void Initialize();
        void Draw();
        void Print();
        bool CheckIfHidden(Position pos);
        void MakeBombs(Position firstClickPos);
        void CalculateAdjacentBombs();
        void MakeFlags(Position pos);
        void RevealCell(Position pos);
        void Restart();
        bool IsGameOver() const;
        bool HasWon() const;

        int grid[16][30]; // 16 rows, 30 columns, 0 = hidden, 1 = revealed, 2 = flagged
        int bombs[16][30]; // 16 rows, 30 columns -1 = bomb, 0-8 = number of adjacent bombs
        int firstClick;
        bool gameOver;
        bool won;
    private:
        int numRows;
        int numCols;
        int cellSize;
        int totalValidCells;
};
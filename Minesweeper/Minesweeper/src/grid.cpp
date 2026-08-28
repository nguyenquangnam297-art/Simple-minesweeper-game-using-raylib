#include "grid.h"
#include "colors.h"
#include <iostream>
#include <random>

Grid::Grid()
{
    numRows = 16;
    numCols = 30;
    cellSize = 25;
    firstClick = 0;
    totalValidCells = 0;
    gameOver = false;
    won = false;
    Initialize();
}

void Grid::Initialize()
{
    totalValidCells = 0;
    firstClick = 0;
    gameOver = false;
    won = false;
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            grid[row][col] = 0;
            bombs[row][col] = 0;
        }
    }
}

void Grid::Restart()
{
    Initialize();
}

bool Grid::IsGameOver() const
{
    return gameOver;
}

bool Grid::HasWon() const
{
    return won;
}

void Grid::Draw()
{
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            DrawRectangle(col * cellSize + 10, row * cellSize + 50, cellSize, cellSize, white);
            DrawRectangleLines(col * cellSize + 10, row * cellSize + 50, cellSize, cellSize, gray);
        }
    }
}

bool Grid::CheckIfHidden(Position pos)
{
    if(grid[pos.row][pos.collumn] == 0)
    {
        return true;
    }
    return false;
}

void Grid::MakeBombs(Position firstClickPos)
{
    srand(time(NULL)); 
    int mineCounter = 0;
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {

            if(row >= firstClickPos.row - 1 && row <= firstClickPos.row + 1 && col >= firstClickPos.collumn - 1 && col <= firstClickPos.collumn + 1)
            {
                continue;
            }
            totalValidCells++;
        }
    }

    int checked = 0;
    for(int row = 0; row < numRows; row++){
        for(int col = 0; col < numCols; col++){
            if(row >= firstClickPos.row - 1 && row <= firstClickPos.row + 1 && col >= firstClickPos.collumn - 1 && col <= firstClickPos.collumn + 1)
            {
                continue; 
            }

            checked++;
            int left = 99 - mineCounter; 
            int squaresRemaining = totalValidCells - checked + 1; 
            
            if(left == 0){
                CalculateAdjacentBombs();
                return;
            }
            if(rand() % squaresRemaining < left){
                bombs[row][col] = -1; 
                mineCounter++;
            }
        }
    }
    CalculateAdjacentBombs();
}

void Grid::Print()
{
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            std::cout << bombs[row][col] << " ";
        }
        std::cout << std::endl;
    }
}

void Grid::CalculateAdjacentBombs()
{
    for(int row = 0; row < numRows; row++)
    {
        for(int col = 0; col < numCols; col++)
        {
            if(bombs[row][col] == -1)
            {
                for(int dr = -1; dr <= 1; dr++)
                {
                    for(int dc = -1; dc <= 1; dc++)
                    {
                        int newRow = row + dr;
                        int newCol = col + dc;
                        if(newRow >= 0 && newRow < numRows && newCol >= 0 && newCol < numCols && bombs[newRow][newCol] != -1)
                        {
                            bombs[newRow][newCol]++;
                        }
                    }
                }
            }
        }
    }
}

void Grid::MakeFlags(Position pos)
{
    if(gameOver || grid[pos.row][pos.collumn] == 1)
    {
        return;
    }

    if(grid[pos.row][pos.collumn] == 2)
    {
        grid[pos.row][pos.collumn] = 0; 
    }
    else if(grid[pos.row][pos.collumn] == 0)
    {
        grid[pos.row][pos.collumn] = 2; 

    }
}

void Grid::RevealCell(Position pos)
{
    if(gameOver || grid[pos.row][pos.collumn] == 2)
    {
        return;
    }

    if(bombs[pos.row][pos.collumn] == -1)
    {
        std::cout << "Game Over! Clicked on a bomb at: (" << pos.row << ", " << pos.collumn << ")" << std::endl;
        gameOver = true;
        for(int row = 0; row < numRows; row++)
        {
            for(int col = 0; col < numCols; col++)
            {
                if(bombs[row][col] == -1)
                {
                    grid[row][col] = 1;
                }
            }
        }
        return;
    }

    if(grid[pos.row][pos.collumn] != 0)
    {
        return;
    }

    grid[pos.row][pos.collumn] = 1;
    totalValidCells--;
    if(totalValidCells == 0)
    {
        std::cout << "Congratulations! You've cleared the minefield!" << std::endl;
        gameOver = true;
        won = true;
        return;
    }

    if(bombs[pos.row][pos.collumn] != 0)
    {
        return; 
    }

    for(int dr = -1; dr <= 1; dr++)
    {
        for(int dc = -1; dc <= 1; dc++)
        {
            int newRow = pos.row + dr;
            int newCol = pos.collumn + dc;
            if(newRow >= 0 && newRow < numRows && newCol >= 0 && newCol < numCols)
            {
                if(grid[newRow][newCol] == 0)
                {
                    RevealCell(Position(newRow, newCol));
                }
            }
        }
    }
}
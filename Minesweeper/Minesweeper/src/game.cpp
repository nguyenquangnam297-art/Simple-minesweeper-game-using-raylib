#include "game.h"
#include "grid.h"
#include "square.h"
#include "colors.h"
#include <iostream>

Game::Game()
{
    grid = Grid();
}

void Game::Draw()
{
    grid.Draw();

    for(int row = 0; row < 16; row++)
    {
        for(int col = 0; col < 30; col++)
        {
            Position pos(row, col);
            square.DrawState(pos, grid.grid[row][col], grid.bombs[row][col]);
        }
    }

    if(grid.IsGameOver())
    {
        const char* message = grid.HasWon() ? "You win! Press R to restart" : "Game over! Press R to restart";
        DrawText(message, 250, 15, 20, grid.HasWon() ? GREEN : red);
    }
}

void Game::Update()
{
    if(IsKeyPressed(KEY_R))
    {
        grid.Restart();
        return;
    }

    if(grid.IsGameOver())
    {
        return;
    }

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        int x = GetMouseX();
        int y = GetMouseY();
        Position pos = square.getCellPosition(x, y);
        if(pos.row != -1 && pos.collumn != -1)
        {
            if(grid.firstClick == 0)
            {
                grid.MakeBombs(pos);
                grid.firstClick = 1;
            }
            if(grid.CheckIfHidden(pos))
            {
                grid.RevealCell(pos);
            }
        }
    }
    else if(IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
    {
        int x = GetMouseX();
        int y = GetMouseY();
        Position pos = square.getCellPosition(x, y);
        if(pos.row != -1 && pos.collumn != -1) 
        {
            grid.MakeFlags(pos);
        }
    }
}
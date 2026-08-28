#include <raylib.h>
#include "colors.h"
#include "game.h"

int main() 
{
    InitWindow(770, 460, "raylib minesweeper");
    SetTargetFPS(60);

    Game game = Game();

    while(WindowShouldClose() == false){
        game.Update();
        BeginDrawing();
        ClearBackground(gray);
        DrawRectangle(10,50,750,400, white);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
}
#include "raylib.h"
#include "gamescreen.h"
#include "game.h"
#include "gameclock.h"
#include "lane.h"
#include "obstacle.h"
#include "player.h"
#include "score.h"
int main(void)
{
    InitWindow(700, 700, "Late Na Ako");
    SetTargetFPS(60);
    GameScreen currentScreen = MENU;
    while (!WindowShouldClose())
    {
        UpdateScreen(&currentScreen);
        BeginDrawing();
        DrawScreen(&currentScreen);
        EndDrawing();
    }
    UnloadTexture(scoreboard);
    UnloadTexture(valbox);
    UnloadTexture(timeOrb);
    UnloadTexture(environment);
    for (int i = 0; i < 8; i++)
    {
        UnloadTexture(obsText[i]);
    }
    UnloadTexture(playerText);
    UnloadTexture(ScoreOrb);
    CloseWindow();
    return 0;
}

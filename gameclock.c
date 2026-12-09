#include "gameclock.h"

float gameTime = 60.0f;

void InitClock(void)
{
    gameTime = 60.0f;
}

void UpdateClock(void)
{
    if (gameTime > 0)
    {
        gameTime -= GetFrameTime();
    }

    if (gameTime < 0)
    {
        gameTime = 0;
    }
}
<<<<<<< Updated upstream

void DrawClock(void)
{
    DrawText(TextFormat("TIME: %.1f", gameTime),
             (GetScreenWidth()*1)/4 , 20, 30, WHITE);
}

void InitTimeOrb(void)
{

=======
void DrawClock(void)
{
    DrawText(TextFormat("TIME\n %.1f", gameTime), (177-MeasureText("TIME\n %1.f",20)) /2 + 523, 20, 20, WHITE);
>>>>>>> Stashed changes
}

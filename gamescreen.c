#include "raylib.h"
#include "gamescreen.h"
#include "menu.h"
#include "game.h"
road lanes[LANE_COUNT];
Player player;
Obstacle obs[MAX_OBSTACLES];
int gameInitialized = 0;
void UpdateScreen(GameScreen *currentScreen)
{
    InitMenu();
    switch (*currentScreen)
    {
        case MENU:
            UpdateMenu(currentScreen);
            break;
        case SCORESCREEN:
            if (IsKeyPressed(KEY_ENTER))
            {
                *currentScreen = MENU;
            }
            break;
        case GAMEPLAY:
            if (!gameInitialized)
            {
                InitGame(lanes, &player, obs);
                gameInitialized = 1;
            }
            if (IsKeyPressed(KEY_ESCAPE))
            {
                *currentScreen = MENU;
                gameInitialized = 0;
            }
            else
            {
                UpdateGame(lanes, &player, obs);
                if (CheckGameOver(player, obs))
                {
                    if ((int)score > topScores[4].score)
                    {
                        topScores[4].score = (int)score;
                        for (int i = 4; i > 0 && topScores[i].score > topScores[i - 1].score; i--)
                        {
                            PlayerScore temp = topScores[i];
                            topScores[i] = topScores[i - 1];
                            topScores[i - 1] = temp;
                        }
                    }
                    *currentScreen = GAMEOVER;
                }
            }
            break;
        case GAMEOVER:
            {
                int width = GetScreenWidth();
                int height = GetScreenHeight();
                Rectangle retryButton = {(width - 240) / 2, height / 2 + 75, 240, 50};
                Rectangle menuButton = {(width - 240) / 2, height / 2 + 140, 240, 50};
                Vector2 mouse = GetMousePosition();
                if (IsKeyPressed(KEY_R) ||
                    (CheckCollisionPointRec(mouse, retryButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
                {
                    gameInitialized = 0;
                    *currentScreen = GAMEPLAY;
                }
                else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_M) ||
                         (CheckCollisionPointRec(mouse, menuButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
                {
                    gameInitialized = 0;
                    *currentScreen = MENU;
                }
            }
            break;
    }
}
void DrawScreen(GameScreen *currentScreen)
{
    ClearBackground(BLACK);
    switch (*currentScreen)
    {
        case MENU:
            DrawMenu();
            break;
        case SCORESCREEN:
            ShowScores();
            break;
        case GAMEPLAY:
            DrawGame(lanes, player, obs);
            break;
        case GAMEOVER:
            GameOver();
            break;
    }
}

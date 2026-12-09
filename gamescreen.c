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
                static int gameOverSelection = 0;
                int width = GetScreenWidth();
                Rectangle retryButton = {(width - 220) / 2, 415, 220, 32};
                Rectangle menuButton  = {(width - 220) / 2, 445, 220, 32};
                Vector2 mouse = GetMousePosition();

                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) ||
                    IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                {
                    gameOverSelection = (gameOverSelection + 1) % 2;
                }

                if (CheckCollisionPointRec(mouse, retryButton))
                {
                    gameOverSelection = 0;
                }
                else if (CheckCollisionPointRec(mouse, menuButton))
                {
                    gameOverSelection = 1;
                }

                int clickedRetry = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                                   CheckCollisionPointRec(mouse, retryButton);
                int clickedMenu  = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                                   CheckCollisionPointRec(mouse, menuButton);

                if (IsKeyPressed(KEY_R) || clickedRetry ||
                    ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) && gameOverSelection == 0))
                {
                    gameInitialized = 0;
                    gameOverSelection = 0;
                    *currentScreen = GAMEPLAY;
                }
                else if (IsKeyPressed(KEY_M) || clickedMenu ||
                         ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) && gameOverSelection == 1))
                {
                    gameInitialized = 0;
                    gameOverSelection = 0;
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

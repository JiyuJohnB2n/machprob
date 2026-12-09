#include "raylib.h"
#include "raymath.h"
#include "menu.h"
#include "score.h"
PlayerScore topScores[5] = {
    {"Player 1", 0},
    {"Player 2", 0},
    {"Player 3", 0},
    {"Player 4", 0},
    {"Player 5", 0},
};

Texture2D menu;

void InitMenu(void)
{
    menu.width = 700;
    menu.height = 700;
    menu = LoadTexture("resources/menu.png");
}

void UpdateMenu(GameScreen *currentScreen)
{

    static int selectedIndex = 0;
    int width = GetScreenWidth();
    Rectangle startButton = {(width - 180) / 2, 400, 180, 32};
    Rectangle scoreButton = {(width - 180) / 2, 440, 180, 32};
    Rectangle exitButton = {(width - 180) / 2, 480, 180, 32};
    Vector2 mouse = GetMousePosition();

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        selectedIndex = (selectedIndex + 2) % 3;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        selectedIndex = (selectedIndex + 1) % 3;
    }

    if (CheckCollisionPointRec(mouse, startButton))
    {
        selectedIndex = 0;
    }
    else if (CheckCollisionPointRec(mouse, scoreButton))
    {
        selectedIndex = 1;
    }
    else if (CheckCollisionPointRec(mouse, exitButton))
    {
        selectedIndex = 2;
    }

    int triggered = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
                    (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                     (CheckCollisionPointRec(mouse, startButton) ||
                      CheckCollisionPointRec(mouse, scoreButton) ||
                      CheckCollisionPointRec(mouse, exitButton)));

    if (triggered)
    {
        if (selectedIndex == 0)
        {
            *currentScreen = GAMEPLAY;
        }
        else if (selectedIndex == 1)
        {
            *currentScreen = SCORESCREEN;
        }
        else if (selectedIndex == 2)
        {
            CloseWindow();
        }
    }
}
void DrawMenu(void)
{
    static float scrollY = 385.0f;
    static int activeItem = 0;
    int width = GetScreenWidth();
    Rectangle startButton = {(width - 180) / 2, 400, 180, 32};
    Rectangle scoreButton = {(width - 180) / 2, 440, 180, 32};
    Rectangle exitButton = {(width - 180) / 2, 480, 180, 32};
    Vector2 mouse = GetMousePosition();
    float dt = GetFrameTime();

    DrawTexture(menu, 0, 0, WHITE);

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        activeItem = (activeItem + 2) % 3;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        activeItem = (activeItem + 1) % 3;
    }
    if (CheckCollisionPointRec(mouse, startButton))
    {
        activeItem = 0;
    }
    else if (CheckCollisionPointRec(mouse, scoreButton))
    {
        activeItem = 1;
    }
    else if (CheckCollisionPointRec(mouse, exitButton))
    {
        activeItem = 2;
    }

    float targetY = 415.f + (activeItem * 30.0f);
    scrollY = Lerp(scrollY, targetY, 14.0f * dt);

    Rectangle selectorBar = {(width - 196) / 2, scrollY, 196, 32};
    DrawRectangleRec(selectorBar, ColorAlpha(BLACK, 0.78f));
    DrawRectangleLinesEx(selectorBar, 2.0f, YELLOW);

    DrawText("START",
             (width - MeasureText("START", 22)) / 2,
             420, 22, (activeItem == 0) ? YELLOW : WHITE);
    DrawText("SCORES",
             (width - MeasureText("SCORES", 22)) / 2,
             450, 22, (activeItem == 1) ? YELLOW : WHITE);
    DrawText("EXIT",
             (width - MeasureText("EXIT", 22)) / 2,
             480, 22, (activeItem == 2) ? YELLOW : WHITE);
}
void ShowScores(void)
{
    int width = GetScreenWidth();
    DrawRectangle(10, 10, width - 20, GetScreenHeight() - 20, GRAY);
    DrawText("TOP SCORES", 250, 100, 20, WHITE);
    DrawText("Rank", 50, 150, 20, WHITE);
    DrawText("Score", width - 150, 150, 20, WHITE);
    for (int i = 0; i < 5; i++)
    {
        Color textColor = WHITE;
        switch (i)
        {
            case 0: textColor = GOLD; break;
            case 1: textColor = LIGHTGRAY; break;
            case 2: textColor = BROWN; break;
        }
        DrawText(topScores[i].name, 50, 200 + (i * 50),
                 25, textColor);
        DrawText(TextFormat("%d", topScores[i].score),
                 width - 150, 200 + (i * 50), 25, textColor);
    }
}
void GameOver(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    const char *scoreText = TextFormat("Score: %d", (int)score);
    Rectangle retryButton = {(width - 240) / 2, height / 2 + 75, 240, 50};
    Rectangle menuButton = {(width - 240) / 2, height / 2 + 140, 240, 50};
    DrawRectangle(10, 10, width - 20, height - 20, GRAY);
    DrawText("GAME OVER",
             (width - MeasureText("GAME OVER", 50)) / 2,
             height / 2 - 90, 50, WHITE);
    DrawText(scoreText,
             (width - MeasureText(scoreText, 30)) / 2,
             height / 2 - 20, 30, WHITE);
    DrawRectangleRec(retryButton, DARKGRAY);
    DrawText("TRY AGAIN (R)",
             (width - MeasureText("TRY AGAIN (R)", 22)) / 2,
             height / 2 + 89, 22, WHITE);
    DrawRectangleRec(menuButton, DARKGRAY);
    DrawText("MAIN MENU (ENTER)",
             (width - MeasureText("MAIN MENU (ENTER)", 22)) / 2,
             height / 2 + 154, 22, WHITE);
}

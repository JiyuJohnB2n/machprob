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

Texture2D menu = {0};
static int selectedIndex = 0;
static float selectorY = 415.0f;

void InitMenu(void)
{
    if (menu.id == 0)
    {
        menu = LoadTexture("resources/menu.png");
    }
}

void UnloadMenu(void)
{
    if (menu.id != 0)
    {
        UnloadTexture(menu);
        menu = (Texture2D){0};
    }
}

void UpdateMenu(GameScreen *currentScreen)
{
    int width = GetScreenWidth();
    Rectangle startButton = {(width - 180) / 2, 415, 180, 32};
    Rectangle scoreButton = {(width - 180) / 2, 445, 180, 32};
    Rectangle exitButton  = {(width - 180) / 2, 475, 180, 32};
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
    int width = GetScreenWidth();
    float dt = GetFrameTime();

    if (menu.id != 0)
    {
        DrawTexture(menu, 0, 0, WHITE);
    }

    float targetY = 415.0f + (selectedIndex * 30.0f);
    selectorY = Lerp(selectorY, targetY, 14.0f * dt);

    Rectangle selectorBar = {(width - 196) / 2, selectorY, 196, 32};
    DrawRectangleRec(selectorBar, ColorAlpha(BLACK, 0.78f));
    DrawRectangleLinesEx(selectorBar, 2.0f, YELLOW);

    DrawText("START",
             (width - MeasureText("START", 22)) / 2,
             420, 22, (selectedIndex == 0) ? YELLOW : WHITE);
    DrawText("SCORES",
             (width - MeasureText("SCORES", 22)) / 2,
             450, 22, (selectedIndex == 1) ? YELLOW : WHITE);
    DrawText("EXIT",
             (width - MeasureText("EXIT", 22)) / 2,
             480, 22, (selectedIndex == 2) ? YELLOW : WHITE);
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
    static int selectedIndex = 0;
    static float selectorY = 415.0f;
    static int initialized = 0;

    int width = GetScreenWidth();
    float dt = GetFrameTime();

    Rectangle retryButton = {(width - 220) / 2, 415, 220, 32};
    Rectangle menuButton  = {(width - 220) / 2, 445, 220, 32};
    Vector2 mouse = GetMousePosition();

    if (!initialized)
    {
        selectedIndex = 0;
        selectorY = 415.0f;
        initialized = 1;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        selectedIndex = (selectedIndex + 1) % 2;
    }
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        selectedIndex = (selectedIndex + 1) % 2;
    }

    if (CheckCollisionPointRec(mouse, retryButton))
    {
        selectedIndex = 0;
    }
    else if (CheckCollisionPointRec(mouse, menuButton))
    {
        selectedIndex = 1;
    }

    if (menu.id != 0)
    {
        DrawTexture(menu, 0, 0, WHITE);
    }

    /* Dim overlay over the menu art so Game Over text stays readable */
    DrawRectangle(0, 0, width, GetScreenHeight(), ColorAlpha(BLACK, 0.45f));

    const char *titleText = "GAME OVER";
    const char *scoreText = TextFormat("SCORE: %d", (int)score);

    DrawText(titleText,
             (width - MeasureText(titleText, 44)) / 2,
             260, 44, YELLOW);
    DrawText(scoreText,
             (width - MeasureText(scoreText, 24)) / 2,
             325, 24, WHITE);

    float targetY = 415.0f + (selectedIndex * 30.0f);
    selectorY = Lerp(selectorY, targetY, 14.0f * dt);

    Rectangle selectorBar = {(width - 236) / 2, selectorY, 236, 32};
    DrawRectangleRec(selectorBar, ColorAlpha(BLACK, 0.78f));
    DrawRectangleLinesEx(selectorBar, 2.0f, YELLOW);

    DrawText("TRY AGAIN",
             (width - MeasureText("TRY AGAIN", 22)) / 2,
             420, 22, (selectedIndex == 0) ? YELLOW : WHITE);
    DrawText("MAIN MENU",
             (width - MeasureText("MAIN MENU", 22)) / 2,
             450, 22, (selectedIndex == 1) ? YELLOW : WHITE);
}

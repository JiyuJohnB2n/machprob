#include "raylib.h"
#include "game.h"

void InitGame(road lanes[], Player *player, Obstacle obs[])
{
    InitLane(lanes);

    InitPlayer(player, lanes, GetScreenHeight() - 80.0f);

    InitObstacle(obs, lanes);

    InitClock();
}

void UpdateGame(road lanes[], Player *player, Obstacle obs[])
{
    UpdateEnvironment();

    UpdatePlayer(player, lanes);

    UpdateClock();

    UpdateObstacle(obs, lanes);
}

void DrawGame(road lanes[], Player player, Obstacle obs[])
{
    ClearBackground(SKYBLUE);

    DrawLane(lanes);

    DrawEnvironment();

    DrawPlayer(player);

    DrawObstacle(obs);

    DrawClock();

}

int CheckGameOver(Player player, Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(player.bounds, obs[i].bounds))
        {
            WaitTime(2.0);
            return 1;
        }
    }

    if (gameTime == 0)
    {
        WaitTime(2.0);
        return 1;
    }

    return 0;
}
}

void InitScoreboard(void)
{
    valbox.width = 149;
    valbox.height = 40;

    scoreboard.width = 177;
    scoreboard.height = 700;

    valbox = LoadTexture("resources/value_box.png");
    scoreboard = LoadTexture("resources/scoreboard.png");
}

void DrawScoreboard()
{
    DrawTexture(scoreboard, 523, 0, WHITE);
    DrawText("SCORE",(149 - MeasureText("SCORE", 25)) / 2 + 537, 20, 25, WHITE);
    DrawTexture(valbox, 537, 50, WHITE);
}
#include "raylib.h"
#include "game.h"

void InitGame(road lanes[], Player *player, Obstacle obs[])
{
    InitLane(lanes);

    InitPlayer(player, lanes, GetScreenHeight() - 80.0f);

    InitObstacle(obs, lanes);

    InitClock();

    InitTimeOrb(lanes, obs);

    InitScore();

    InitScoreOrb(lanes, obs);
}

void UpdateGame(road lanes[], Player *player, Obstacle obs[])
{
    UpdateEnvironment();

    UpdatePlayer(player, lanes);

    UpdateClock();

    UpdateObstacle(obs, lanes);

    UpdateTimeOrb(lanes, obs);

    UpdateScore();

    UpdateScoreOrb(lanes, obs);
}

void DrawGame(road lanes[], Player player, Obstacle obs[])
{
    ClearBackground(SKYBLUE);

    DrawLane(lanes);

    DrawEnvironment();

    DrawPlayer(player);

    DrawObstacle(obs);

    DrawClock();

    DrawTimeOrb();

    DrawScore();

    DrawScoreOrb();
}

int CheckGameOver(Player player, Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(player.bounds, OrbHB)){
            gameTime += 10.0f;
            OrbHB.y = -350.0f;
        }

        if (CheckCollisionRecs(player.bounds, sOrbHB)){
            score += 100.0f;
            sOrbHB.y = -350.0f;
        }

        if (CheckCollisionRecs(player.bounds, obs[i].bounds))
        {
            WaitTime(2.0);
            return 1;
        }
    }

    if (gameTime == 0)
    {
        WaitTime(2.0);
        return 1;
    }

    return 0;
}

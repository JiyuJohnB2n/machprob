#include "gameclock.h"
#include "obstacle.h"

float gameTime = 30.0f;

Texture2D timeOrb;
Rectangle OrbHB = {0};
int orbLane;
float orbSpeed = 250.0f;


void InitClock(void)
{
    gameTime = 30.0f;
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

void DrawClock(void)
{
    DrawText(TextFormat("TIME: %.1f", gameTime),
             (523 - MeasureText("TIME: 00.0", 20)) / 2,
             20, 20, WHITE);
}


int CheckCollisionOrb(Rectangle orb, const Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(orb, obs[i].bounds))
        {
            return 1;
        }
    }

    return 0;
}

void orbSpawn(const road lanes[], const Obstacle obs[], float startY)
{
    OrbHB.width = 24;
    OrbHB.height = 24;
    OrbHB.y = startY;

    int spawncheck = 0;

    while (spawncheck < 20)
    {
        orbLane = GetRandomValue(0, LANE_COUNT - 1);

        OrbHB.x = lanes[orbLane].bounds.x +
                  (lanes[orbLane].bounds.width - OrbHB.width) / 2;

        if (!CheckCollisionOrb(OrbHB, obs))
        {
            break;
        }

        OrbHB.y -= 120.0f;
        spawncheck++;
    }
}

void InitTimeOrb(const road lanes[], const Obstacle obs[])
{
    timeOrb = LoadTexture("resources/timeorb.png");

    orbSpawn(lanes, obs, -350.0f);
}

void UpdateTimeOrb(const road lanes[], const Obstacle obs[])
{
    float dt = GetFrameTime();

    OrbHB.y += orbSpeed * dt;

    if (OrbHB.y > GetScreenHeight())
    {
        orbSpawn(lanes, obs, -350.0f);
    }
}

void DrawTimeOrb(void)
{
    DrawTexture(timeOrb, OrbHB.x, OrbHB.y, WHITE);
}
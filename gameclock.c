#include "gameclock.h"
#include "obstacle.h"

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
void DrawClock(void)
{
    DrawText(TextFormat("TIME: %.1f", gameTime),
             (GetScreenWidth()*1)/4 , 20, 30, WHITE);
}

Texture2D timeOrb;
Rectangle OrbHB = {0};
int orbLane;
float orbSpeed = 250.0;

void orbSpawn(const road lane[], const Obstacle obs[], float startY){
    OrbHB.width = 24;
    OrbHB.height = 24;

    orbLane = GetRandomValue(0, LANE_COUNT - 1);

    OrbHB.x = lane[orbLane].bounds.x + (lane[orbLane].bounds.width - OrbHB.width) / 2;

    OrbHB.y = startY;

    int spawncheck = 0;
    while (spawncheck < 20)
    {
        int overlaps = 0;

        for (int i = 0; i < MAX_OBSTACLES; i++)
        {
            if (CheckCollisionRecs(OrbHB, obs[i].bounds))
            {
                overlaps = 1;
                break;
            }
        }

        if (!overlaps)
        {
            break;
        }

        orbLane = GetRandomValue(0, LANE_COUNT - 1);
        OrbHB.x = lane[orbLane].bounds.x + (lane[orbLane].bounds.width - OrbHB.width) / 2;
        OrbHB.y -= 120.0f;
        spawncheck++;
    }
}

void InitTimeOrb(const road lanes[], const Obstacle obs[]){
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

void DrawTimeOrb(void){
    DrawTexture(timeOrb, OrbHB.x, OrbHB.y, WHITE);
}

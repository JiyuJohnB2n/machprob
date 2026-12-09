#include "gameclock.h"
#include "gameclock.h"
#include "obstacle.h"


float gameTime = 30.0f;

float gameTime = 60.0f;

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
             (GetScreenWidth()*1)/4 , 20, 30, WHITE);
}

void InitTimeOrb(void)
{

void DrawClock(void)
{
    DrawText(TextFormat("TIME\n %.1f", gameTime), (177-MeasureText("TIME\n %1.f",20)) /2 + 523, 20, 20, WHITE);
}

Texture2D timeOrb;
Rectangle OrbHB = {0};
int orbLane;
float orbSpeed = 250.0;

void orbSpawn(const road lane[], const Obstacle obs[], float startY){
    OrbHB.width = 30;
    OrbHB.height = 33;

    orbLane = GetRandomValue(0, LANE_COUNT - 1);

    OrbHB.x = lane[orbLane].bounds.x + (lane[orbLane].bounds.width - OrbHB.width) / 2;

    OrbHB.y = startY;

    int spawncheck = 0;
    while (spawncheck < 20)
    {
        orbLane = GetRandomValue(0, LANE_COUNT - 1);
        OrbHB.x = lane[orbLane].bounds.x + (lane[orbLane].bounds.width - OrbHB.width) / 2;
        if(CheckCollisionOrb(OrbHB, obs)) break;
        OrbHB.y -= 250.0f;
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

bool CheckCollisionOrb(Rectangle orb, Obstacle obs[])
{
    for (int i = 0; i < 8; i++) {
            for (int j = i +1 ; j < 8 ; j++){
                if(CheckCollisionRecs(orb, obs[i].bounds)) return 1;
            }
    }
    return 0;
}

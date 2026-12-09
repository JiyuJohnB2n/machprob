#include "score.h"
#include "obstacle.h"

extern float scrollSpeed;

float score;
float scoreIncrement = 10;

void InitScore(void)
{
    score = 0.0f;
}

void UpdateScore(void)
{
    score += scoreIncrement * GetFrameTime();
}

void DrawScore(void)
{
    DrawText(TextFormat("%d", (int)score), 545, 58, 20, WHITE);
}

Texture2D ScoreOrb = {0};
Rectangle sOrbHB = {0};
int sOrbLane = 0;
float sOrbSpeed = 250.0f;

static int CheckCollisionScoreOrb(Rectangle orb, const Obstacle obs[])
{
    Rectangle checkZone = {
        orb.x - 12.0f,
        orb.y - 160.0f,
        orb.width + 24.0f,
        orb.height + 240.0f
    };
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        if (CheckCollisionRecs(checkZone, obs[i].bounds))
        {
            return 1;
        }
    }
    return 0;
}

void sOrbSpawn(const road lane[], const Obstacle obs[], float startY)
{
    sOrbHB.width = 24;
    sOrbHB.height = 24;
    float baseY = (startY < 0.0f) ? -60.0f : startY;
    int placed = 0;

    for (int step = 0; step < 16 && !placed; step++)
    {
        float candidateY = baseY - (step * 70.0f);
        for (int attempt = 0; attempt < LANE_COUNT; attempt++)
        {
            int laneIdx = (GetRandomValue(0, LANE_COUNT - 1) + attempt) % LANE_COUNT;
            sOrbHB.x = lane[laneIdx].bounds.x +
                       (lane[laneIdx].bounds.width - sOrbHB.width) / 2.0f;
            sOrbHB.y = candidateY;
            if (!CheckCollisionScoreOrb(sOrbHB, obs))
            {
                sOrbLane = laneIdx;
                placed = 1;
                break;
            }
        }
    }

    if (!placed)
    {
        sOrbLane = GetRandomValue(0, LANE_COUNT - 1);
        sOrbHB.x = lane[sOrbLane].bounds.x +
                   (lane[sOrbLane].bounds.width - sOrbHB.width) / 2.0f;
        sOrbHB.y = -400.0f;
        while (CheckCollisionScoreOrb(sOrbHB, obs) && sOrbHB.y > -2000.0f)
        {
            sOrbHB.y -= 80.0f;
        }
    }
}

void InitScoreOrb(const road lanes[], const Obstacle obs[])
{
    if (ScoreOrb.id == 0)
    {
        ScoreOrb = LoadTexture("resources/scoreorb.png");
    }
    sOrbSpeed = scrollSpeed;
    sOrbSpawn(lanes, obs, -120.0f);
}

void UpdateScoreOrb(const road lanes[], const Obstacle obs[])
{
    float dt = GetFrameTime();
    sOrbSpeed = scrollSpeed;
    sOrbHB.y += sOrbSpeed * dt;

    if (sOrbHB.y > GetScreenHeight())
    {
        sOrbSpawn(lanes, obs, -60.0f);
    }
}

void DrawScoreOrb(void)
{
    if (ScoreOrb.id != 0 && sOrbHB.y >= -sOrbHB.height && sOrbHB.y <= GetScreenHeight())
    {
        DrawTexture(ScoreOrb, sOrbHB.x, sOrbHB.y, WHITE);
    }
}

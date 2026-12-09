#include "obstacle.h"

Texture2D obsText[7];

void InitObstacle(Obstacle obs[], const road lanes[])
{
    obsText[0] = LoadTexture("resources/car2.png");
    obsText[1] = LoadTexture("resources/car3.png");
    obsText[2] = LoadTexture("resources/jeep1.png");
    obsText[3] = LoadTexture("resources/jeep2.png");
    obsText[4] = LoadTexture("resources/jeep3.png");
    obsText[5] = LoadTexture("resources/truck1.png");
    obsText[6] = LoadTexture("resources/truck2.png");
    obsText[7] = LoadTexture("resources/trike.png");

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
        obs[i].vehicletype = GetRandomValue(0, 7);
        switch (obs[i].vehicletype) {
            case 0 ... 1 :
               obs[i].bounds.width = 28;
               obs[i].bounds.height = 50;
               break;
            case 2 ...5:
               obs[i].bounds.width = 30;
               obs[i].bounds.height = 84;
               break;
            case 6:
               obs[i].bounds.width = 32;
               obs[i].bounds.height = 125;
               break;
            case 7:
                obs[i].bounds.width = 36;
                obs[i].bounds.height = 42;
        }
        obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                        + (lanes[obs[i].currentLane].bounds.width
                        - obs[i].bounds.width) / 2;

        obs[i].bounds.y = -100 - (i * 180);

        obs[i].speed = 250;
    }
}


void UpdateObstacle(Obstacle obs[], const road lanes[])
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].bounds.y += obs[i].speed * dt;

         switch (obs[i].vehicletype) {
            case 0 ... 1 :
               obs[i].bounds.width = 28;
               obs[i].bounds.height = 50;
               break;
            case 2 ...5:
               obs[i].bounds.width = 30;
               obs[i].bounds.height = 84;
               break;
            case 6:
               obs[i].bounds.width = 32;
               obs[i].bounds.height = 125;
               break;
        }

        if (obs[i].bounds.y > GetScreenHeight())
        {
    obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
    obs[i].vehicletype = GetRandomValue(0, 6);

    obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                    + (lanes[obs[i].currentLane].bounds.width
                    - obs[i].bounds.width) / 2;

    obs[i].bounds.y = -200.0f;
        }
    }
}

void DrawObstacle(Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        DrawTexture(obsText[obs[i].vehicletype],obs[i].bounds.x,obs[i].bounds.y, WHITE);
        // DrawRectangleRec(obs[i].bounds, RED);
    }
}
#include "obstacle.h"
#include "gameclock.h"

Texture2D obsText[8];

static void SetVehicleSize(Obstacle *o)

{
    switch (o->vehicletype) {
        case 0 ... 1: o->bounds.width = 28; o->bounds.height = 50;  break;
        case 2 ... 5: o->bounds.width = 30; o->bounds.height = 84;  break;
        case 6:       o->bounds.width = 32; o->bounds.height = 125; break;
        case 7:       o->bounds.width = 36; o->bounds.height = 42;  break;
    }
}

void InitObstacle(Obstacle obs[], const road lanes[])
{
    obsText[0] = LoadTexture("resources/car2.png");
    obsText[1] = LoadTexture("resources/car3.png");
    obsText[2] = LoadTexture("resources/jeep1.png");
    obsText[3] = LoadTexture("resources/jeep2.png");
    obsText[4] = LoadTexture("resources/jeep3.png");
    obsText[5] = LoadTexture("resources/truck1.png");
    obsText[6] = LoadTexture("resources/truck2.png");
    obsText[7] = LoadTexture("resources/trike.png");

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
        obs[i].vehicletype = GetRandomValue(0, 7);
        SetVehicleSize(&obs[i]);

        obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                        + (lanes[obs[i].currentLane].bounds.width
                        - obs[i].bounds.width) / 2;

        obs[i].bounds.y = -100 - (i * 180);   // 180 > tallest vehicle (125), so no overlap
        obs[i].speed = 250;
    }
}

void UpdateObstacle(Obstacle obs[], const road lanes[])
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].bounds.y += obs[i].speed * dt;

        if (obs[i].bounds.y > GetScreenHeight())
        {
            obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
            obs[i].vehicletype = GetRandomValue(0, 7);
            SetVehicleSize(&obs[i]);   // size must be right before using width/height

            obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                            + (lanes[obs[i].currentLane].bounds.width
                            - obs[i].bounds.width) / 2;

            // Start just above the screen...
            obs[i].bounds.y = -obs[i].bounds.height;

            // ...then push up above any vehicle in the same lane that's too close
            for (int j = 0; j < MAX_OBSTACLES; j++)
            {
                if (j == i || obs[j].currentLane != obs[i].currentLane) continue;

                if (obs[j].bounds.y - obs[i].bounds.height - 20 < obs[i].bounds.y)
                    obs[i].bounds.y = obs[j].bounds.y - obs[i].bounds.height - 20;
            }
        }
    }
}

void DrawObstacle(Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        DrawTexture(obsText[obs[i].vehicletype], obs[i].bounds.x, obs[i].bounds.y, WHITE);
        DrawText(TextFormat("%d", i), obs[i].bounds.x, obs[i].bounds.y, 40, RED);
    }
}
#include "obstacle.h"
#include "gameclock.h"
#include "score.h"

Texture2D obsText[8];

void InitObstacle(Obstacle obs[], const road lanes[])
{
    obsText[0] = LoadTexture("resources/car2.png");
    obsText[1] = LoadTexture("resources/car3.png");
    obsText[2] = LoadTexture("resources/jeep1.png");
    obsText[3] = LoadTexture("resources/jeep2.png");
    obsText[4] = LoadTexture("resources/jeep3.png");
    obsText[5] = LoadTexture("resources/truck1.png");
    obsText[6] = LoadTexture("resources/truck2.png");
    obsText[7] = LoadTexture("resources/trike.png");

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
        obs[i].vehicletype = GetRandomValue(0, 7);

        switch (obs[i].vehicletype) {
            case 0 ... 1 :
               obs[i].bounds.width = 28;
               obs[i].bounds.height = 50;
               break;
            case 2 ...5:
               obs[i].bounds.width = 30;
               obs[i].bounds.height = 84;
               break;
            case 6:
               obs[i].bounds.width = 32;
               obs[i].bounds.height = 125;
               break;
            case 7:
                obs[i].bounds.width = 36;
                obs[i].bounds.height = 42;
                break;
        }
        obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                        + (lanes[obs[i].currentLane].bounds.width
                        - obs[i].bounds.width) / 2;

        obs[i].bounds.y = -100 - (i * 180);

        obs[i].speed = 250;
    }
}


void UpdateObstacle(Obstacle obs[], const road lanes[])
{
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        obs[i].bounds.y += obs[i].speed * dt;

         switch (obs[i].vehicletype) {
            case 0 ... 1 :
               obs[i].bounds.width = 28;
               obs[i].bounds.height = 50;
               break;
            case 2 ... 5:
               obs[i].bounds.width = 30;
               obs[i].bounds.height = 84;
               break;
            case 6:
               obs[i].bounds.width = 32;
               obs[i].bounds.height = 125;
               break;
        }

        if (obs[i].bounds.y > GetScreenHeight())
        {
    obs[i].currentLane = GetRandomValue(0, LANE_COUNT - 1);
    obs[i].vehicletype = GetRandomValue(0, 6);

    obs[i].bounds.x = lanes[obs[i].currentLane].bounds.x
                    + (lanes[obs[i].currentLane].bounds.width
                    - obs[i].bounds.width) / 2;

    obs[i].bounds.y = -200.0f;
        }
    }
}

void DrawObstacle(Obstacle obs[])
{
    for (int i = 0; i < MAX_OBSTACLES; i++)
    {
        DrawTexture(obsText[obs[i].vehicletype],obs[i].bounds.x,obs[i].bounds.y, WHITE);
        // DrawRectangleRec(obs[i].bounds, RED);
    }
}

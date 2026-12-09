#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "raylib.h"
#include "lane.h"
#include "gameclock.h"

#define MAX_OBSTACLES 7

typedef struct {
    int currentLane;
    Rectangle bounds;
    float speed;
    Color color;
    int vehicletype;
} Obstacle;

extern Texture2D obsText[8];



void InitObstacle(Obstacle obs[], const road lanes[]);
void UpdateObstacle(Obstacle obs[], const road lanes[]);
void DrawObstacle(Obstacle obs[]);
bool CheckCollision(Obstacle obs[]);

#endif

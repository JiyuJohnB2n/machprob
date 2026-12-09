#ifndef GAMECLOCK_H
#define GAMECLOCK_H

#include "raylib.h"
#include "obstacle.h"
#include "player.h"
#include "gamescreen.h"

extern float gameTime;

void InitClock(void);
void DrawClock(void);
void UpdateClock(void);

extern Texture2D timeOrb;
extern Rectangle OrbHB;
void InitTimeOrb(const road lanes[], const Obstacle obs[]);
void DrawTimeOrb(void);
void UpdateTimeOrb(const road lanes[], const Obstacle obs[]);

#endif

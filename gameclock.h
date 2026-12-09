#ifndef GAMECLOCK_H
#define GAMECLOCK_H

#include "raylib.h"

extern float gameTime;

void InitClock(void);
void DrawClock(void);
void UpdateClock(void);

void InitTimeOrb(void);
void DrawTimeOrb(void);
<<<<<<< Updated upstream
void UpdateTimeOrb(void);
=======
void UpdateTimeOrb(const road lanes[], const Obstacle obs[]);
bool CheckCollisionOrb(Rectangle orb, Obstacle obs[]);
>>>>>>> Stashed changes

#endif

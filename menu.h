#ifndef MENU_H
#define MENU_H
#include "gamescreen.h"

typedef struct {
    char name[20];
    int score;
} PlayerScore;

extern PlayerScore topScores[5];

void InitMenu(void);
void UnloadMenu(void);
void UpdateMenu(GameScreen *currentScreen);
void DrawMenu(void);
void ShowScores(void);
void GameOver(void);
#endif

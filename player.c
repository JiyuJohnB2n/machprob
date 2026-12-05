#include "player.h"
#include "raylib.h"

Texture2D playerText;

void InitPlayer(Player *player, const road lane[], float startY) {

    player->currentLane = 1;

    player->bounds.width = 60.0f;
    player->bounds.height = 70.0f;

    player->bounds.x = lane[player->currentLane].bounds.x
                     + (lane[player->currentLane].bounds.width
                     - player->bounds.width) / 2;

    player->bounds.y = startY;

    player->speed = 250.0f;

    playerText = LoadTexture("resources/car1.png");
}

void UpdatePlayer(Player *player, const road lane[]) {

    float dt = GetFrameTime();

   if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))  && player->currentLane > 0)
{
    player->currentLane--;
    player->bounds.x = lane[player->currentLane].bounds.x
                     + (lane[player->currentLane].bounds.width
                     - player->bounds.width) / 2;
}

if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && player->currentLane < LANE_COUNT - 1)
{
    player->currentLane++;

    player->bounds.x = lane[player->currentLane].bounds.x
                     + (lane[player->currentLane].bounds.width
                     - player->bounds.width) / 2;
}
if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player->bounds.y -= player->speed*dt;
if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player->bounds.y += player->speed*dt;
}


void DrawPlayer(Player player) {
    DrawTexture(playerText,player.bounds.x,player.bounds.y, WHITE);
}

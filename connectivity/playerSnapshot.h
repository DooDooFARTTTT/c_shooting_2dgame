#pragma once

typedef struct PlayerSnapshot{
    char name[16];
    int hp;
    float posX;
    float posY;
    float speedX;
    float speedY;
    float directionDegree;
}PlayerSnapshot;

void drawPlayerSnapshot(PlayerSnapshot* playerSnapshot);
PlayerSnapshot convertPlayerToSnapshot(void* p);
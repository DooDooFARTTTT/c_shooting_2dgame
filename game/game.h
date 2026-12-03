#pragma once
#include "..\player/player.h"

#define MAX_PLAYER 10

typedef struct Game{
    int curretMaxPlayer;
    int numPlayer;
    char* gameName;
    Player* players[10];
}Game;


void bulletCollisions(Game* game);
void boh(Proiettile* proiettili, int ownerId, Game* game);
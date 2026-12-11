#pragma once
#include "..\completeJet/completeJet.h"
#define EXPLODE_DURATION_MS 500
#define EXPLOSION_RADIUS 200

typedef struct Player{
    char name[64];
    int points;
    CompleteJet completeJet;
    float explosionProgress;
}Player;

Player* buildPlayer(char* name);
void showPlayerStats(Player* player, int offsetX, int offsetY, bool airBrakesOn);
void drawPlayerSpeed(CompleteJet *c_jet, int offsetX, int offsetY, int fontSize);
void drawPlayerLifePoint(Player* player, int offsetX, int offsetY, int fontSize);
void explodePlayer(Player* player, float *animationProgress);
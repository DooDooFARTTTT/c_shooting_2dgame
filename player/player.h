#pragma once

#include "..\completeJet/completeJet.h"

typedef struct Player{
    char name[64];
    int points;
    CompleteJet completeJet;
}Player;

Player* buildPlayer(char* name);
void showPlayerStats(Player* player, int offsetX, int offsetY, bool airBrakesOn);
void drawPlayerSpeed(CompleteJet *c_jet, int offsetX, int offsetY, int fontSize);
void drawPlayerLifePoint(Player* player, int offsetX, int offsetY, int fontSize);
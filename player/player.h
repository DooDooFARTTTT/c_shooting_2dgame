#pragma once

#include "..\completeJet/completeJet.h"

typedef struct Player{
    char name[64];
    int points;
    CompleteJet completeJet;
}Player;

Player* buildPlayer(char* name);
void showPlayerStats(Player* player, int offsetX, int offsetY);
void drawPlayerSpeed(CompleteJet *c_jet, int offsetX, int offsetY, int fontSize);
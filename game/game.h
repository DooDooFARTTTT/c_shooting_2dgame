#pragma once
#include "..\player/player.h"

#define MAX_PLAYER 10
#define GAME_PLAYER_CAP_REACHER 1
#define STRUCT_PLAYER_CAP_REACHED 2
#define FONT_SIZE 22
#define DOWNSPACE (FONT_SIZE + 3)
#define OUTERBOX_SIZE_X 225
#define PLAYER_NAME_SIZE 30
#define OUT_OF_SCREEN 67

extern const Vector2 OUTERBOX_SIZE;
extern const Vector2 INERBOX_SIZE;
extern const Vector2 BOTTOM_LEFT;
extern const Vector2 BOTTOM_RIGHT;

typedef struct Game{
    int curretMaxPlayer;
    int numPlayer;
    const char* gameName;
    Player* players[10];
}Game;

Game buildGame(const char* gameName, int curretMaxPlayer);
int addPlayer(Game* game, Player* player);
void gameInit(Game* game, Player* players[], int playerNumber);
void spawnPlayer(Game* game);
void resetta_gioco(Game* game);

void showHUDs(Game* game);
void showHUD(Player* player, int offsetX, int offsetY);
void DrawPlayerName(char* name, const int posX, const int posY);

void bulletCollisions(Game* game);
void boh(Proiettile* proiettili, int ownerId, Game* game);

void updateGamePositions(Game* game);
char checkIfIsOutOfScreen(Vector2 position);

void drawGameBullets(Game* game);
void drawGameMissles(Game* game);
void drawGameTriangle(Game* game);
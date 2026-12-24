#include "playerSnapshot.h"
#include "raylib.h"
#include "string.h"
#include "../player/player.h"
#include "../geometry/triangle.h"


PlayerSnapshot convertPlayerToSnapshot(void* p){
    Player *player = (Player*)p;
    PlayerSnapshot newPlayer = {0};

    strncpy(newPlayer.name, player->name, 16);
    newPlayer.posX = player->completeJet.position.x;
    newPlayer.posX = player->completeJet.position.y;
    newPlayer.speedX = player->completeJet.speed.x;
    newPlayer.speedY = player->completeJet.speed.y;
    newPlayer.hp = player->completeJet.resistenzaAttuale;

    return newPlayer;
}

void drawPlayerSnapshot(PlayerSnapshot* playerSnapshot){
    Triangolo triangolo = buildTriangle((Vector2){playerSnapshot->posX, playerSnapshot->posY}, 10);
    disegnaTriangolo(&triangolo, RED);
}
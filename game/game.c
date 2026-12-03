#include "game.h"
#include "string.h"

#define GAME_PLAYER_CAP_REACHER 1
#define STRUCT_PLAYER_CAP_REACHER 2


Game buildGame(char* gameName, int curretMaxPlayer){
    Game newGame;

    strcpy(newGame.gameName, gameName);
    newGame.curretMaxPlayer = curretMaxPlayer;
    newGame.numPlayer = 0;
}

int addPlayer(Game* game, Player* player){
    if(game->numPlayer >= MAX_PLAYER){
        return STRUCT_PLAYER_CAP_REACHER;
    }

    if(game->numPlayer >= game->curretMaxPlayer){
        return STRUCT_PLAYER_CAP_REACHER;
    }

    game->players[game->numPlayer] = player;
    game->numPlayer++;

    return 0;
}

void bulletCollisions(Game* game){
    for(int i = 0; i < game->curretMaxPlayer; i++){
        boh(game->players[i]->completeJet.proiettiliInCampo, i, game);
    }
}

//hitbox DrawCircle(c_jet_ptr->position.x, c_jet_ptr->position.y, 10, RED);

void boh(Proiettile* proiettili, int ownerId, Game* game){
    for(int i = 0; i < game->curretMaxPlayer; i++){
        if(i != ownerId){
            int bulletFound = 0;
            for(int j = 0; j < MAX_ALIVE_BULLETS; j++){
                if((proiettili + j)->alive == true){
                    bulletFound++;

                    if(CheckCollisionCircles(game->players[i]->completeJet.position, 10, (proiettili + j)->position, (proiettili + j)->size)){
                        game->players[i]->completeJet.resistenzaAttuale -= 10;
                        (proiettili + j)->alive = false;
                    }

                    if(bulletFound >= game->players[ownerId]->completeJet.numAliveProjectile){
                        break;
                    }
                }

            }
        }
    }
}

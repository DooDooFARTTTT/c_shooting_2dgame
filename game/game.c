#include "game.h"
#include "..\missle/missle.h"

const Vector2 OUTERBOX_SIZE = {OUTERBOX_SIZE_X, 120};
const Vector2 INERBOX_SIZE = {215, 110};
const Vector2 BOTTOM_LEFT = {OUTERBOX_SIZE_X, SCREEN_HEIGHT};
const Vector2 BOTTOM_RIGHT = {SCREEN_WIDTH, SCREEN_HEIGHT};


Game buildGame(const char* gameName, int curretMaxPlayer){
    Game newGame = {0};

    newGame.gameName = gameName;
    newGame.curretMaxPlayer = curretMaxPlayer;
    newGame.numPlayer = 0;
    return newGame;
}

void gameInit(Game* game, Player* players[], int playerNumber){
    
    for(int i = 0; i < playerNumber; i++){
        addPlayer(game, players[i]);
    }

    resetta_gioco(game);
}

int addPlayer(Game* game, Player* player){
    if(game->numPlayer >= MAX_PLAYER){
        return STRUCT_PLAYER_CAP_REACHED;
    }

    if(game->numPlayer >= game->curretMaxPlayer){
        return STRUCT_PLAYER_CAP_REACHED;
    }

    game->players[game->numPlayer] = player;
    game->numPlayer++;

    return 0;
}

void spawnPlayer(Game* game){
    switch (game->numPlayer){
    case 1:
        game->players[0]->completeJet.position = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
        game->players[0]->completeJet.directionDegree = 90;
        game->players[0]->completeJet.triangolo =  buildTriangle(game->players[0]->completeJet.position, 10);
        break;
    case 2:
        game->players[0]->completeJet.position = (Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT - 30};
        game->players[0]->completeJet.directionDegree = 90;
        game->players[0]->completeJet.triangolo = buildTriangle(game->players[0]->completeJet.position, 10);
        rotate_triangolo(&game->players[0]->completeJet.triangolo, game->players[0]->completeJet.position, game->players[0]->completeJet.directionDegree);

        game->players[1]->completeJet.position = (Vector2){SCREEN_WIDTH / 2, 30};
        game->players[1]->completeJet.directionDegree = 270;
        game->players[1]->completeJet.triangolo = buildTriangle(game->players[1]->completeJet.position, 10);
        rotate_triangolo(&game->players[1]->completeJet.triangolo, game->players[1]->completeJet.position, game->players[1]->completeJet.directionDegree);
        break;
    case 3:
        /* code */
        break;
    case 4:
        /* code */
        break;
    
    default:
        break;
    }
}

void resetta_gioco(Game* game){

    for(int i = 0; i < game->numPlayer; i++){
        game->players[i]->completeJet.speed =(Vector2){0, 0};
        game->players[i]->completeJet.resistenzaAttuale = game->players[i]->completeJet.resistenzaTot;
        game->players[i]->explosionProgress = 0;

        for(int projectile = 0; projectile < MAX_ALIVE_BULLETS; projectile++){
            Proiettile* bullet = &game->players[i]->completeJet.proiettiliInCampo[projectile];
            if(bullet->alive){
                deallocateBullet(&game->players[i]->completeJet, bullet);
            }
        }

        for(int missleN = 0; missleN < MAX_ALIVE_MISSLES; missleN++){
            Missle* missle = &game->players[i]->completeJet.missiliInCampo[missleN];
            *missle = (Missle){0};
        }

        game->players[i]->completeJet.jet.missleLauncher.ricaricaRimasta = 0;
        game->players[i]->completeJet.numAliveMissles = 0;
    }

    spawnPlayer(game);
}

void showHUDs(Game* game){
    for(int i = 0; i < game->numPlayer; i++){
        switch (i){
        case 0:
            showHUD(game->players[i], BOTTOM_LEFT.x, BOTTOM_LEFT.y);
            break;
        case 1:
            showHUD(game->players[i], BOTTOM_RIGHT.x, BOTTOM_RIGHT.y);
            break;
        default:
            break;
        }
    }
}

void showHUD(Player* player, const int posX, const int posY){
    Vector2 HUDPerno = {posX - OUTERBOX_SIZE.x / 2, posY - OUTERBOX_SIZE.y / 2};
    Vector2 TextPerno = {HUDPerno.x - INERBOX_SIZE.x / 2 + 5,  HUDPerno.y - INERBOX_SIZE.y / 2 + 5};


    DrawPlayerName(player->name, HUDPerno.x - OUTERBOX_SIZE.x / 2, HUDPerno.y - OUTERBOX_SIZE.y + PLAYER_NAME_SIZE);
    DrawRectangle(HUDPerno.x - OUTERBOX_SIZE.x / 2, HUDPerno.y - OUTERBOX_SIZE.y / 2, OUTERBOX_SIZE.x, OUTERBOX_SIZE.y, RED);
    DrawRectangle(HUDPerno.x - INERBOX_SIZE.x / 2, HUDPerno.y - INERBOX_SIZE.y / 2, INERBOX_SIZE.x, INERBOX_SIZE.y, BLACK);

    drawPlayerSpeed(&player->completeJet, TextPerno.x, TextPerno.y, FONT_SIZE);
    

    if(player->completeJet.jet.gun.ricarica_rimasta <= 0){
        DrawText("Ready", TextPerno.x, TextPerno.y + DOWNSPACE, FONT_SIZE, GREEN);
    }else{
        DrawText(TextFormat("reload: %.0fms", player->completeJet.jet.gun.ricarica_rimasta), TextPerno.x, TextPerno.y + DOWNSPACE, FONT_SIZE, RED);
    }

    if(player->completeJet.airBraking){
        DrawText("brakes: ON", TextPerno.x, TextPerno.y + DOWNSPACE * 2, FONT_SIZE, RED);
    }else{
        DrawText("brakes: OFF", TextPerno.x, TextPerno.y + DOWNSPACE * 2, FONT_SIZE, GREEN);
    }

    drawPlayerLifePoint(player, TextPerno.x, TextPerno.y + DOWNSPACE * 3, FONT_SIZE);


    /*
    DrawText(TextFormat("Y pos: %.2f", player1->completeJet.position.y), 20, 10, 30, RED);
            DrawText(TextFormat("X pos: %.2f", player1->completeJet.position.x), 20, 40, 30, RED);
            DrawText(TextFormat("Y spd: %.2f", player1->completeJet.speed.y), 20, 70, 30, GREEN);
            DrawText(TextFormat("X spd: %.2f", player1->completeJet.speed.x), 20, 100, 30, GREEN);
            DrawText(TextFormat("P2 hp: %d/%d", player2->completeJet.resistenzaAttuale, player2->completeJet.resistenzaTot), 50, 200, 30, PURPLE);
            DrawText(TextFormat("%.2f", player1->completeJet.weight), 20, SCREEN_HEIGHT - 20, 30, ORANGE);
            drawTotSpeed(&player1->completeJet);*/
}

void DrawPlayerName(char* name, const int posX, const int posY){
    DrawText(name,  posX, posY, PLAYER_NAME_SIZE, WHITE);
}

void bulletCollisions(Game* game){
    for(int i = 0; i < game->numPlayer; i++){
        boh(game->players[i]->completeJet.proiettiliInCampo, i, game);
    }
}

//hitbox DrawCircle(c_jet_ptr->position.x, c_jet_ptr->position.y, 10, RED);

void drawGameMissles(Game* game){
    for(int playerId = 0; playerId < game->numPlayer; playerId++){
        Player* player = game->players[playerId];

        for(int i = 0; i < MAX_ALIVE_MISSLES; i++){
            Missle* missle = &player->completeJet.missiliInCampo[i];

            if(missle->exploding){
                explodeMissle(missle);
                continue;
            }

            if(!missle->alive){
                continue;
            }

            disegnaMissle(missle);

            if(checkIfIsOutOfScreen(missle->position) == OUT_OF_SCREEN){
                //deallocateBullet(&player->completeJet, &player->completeJet.missiliInCampo[i]);
            }
        }
    }
}

void drawGameBullets(Game* game){
    for(int playerId = 0; playerId < game->numPlayer; playerId++){
        Player* player = game->players[playerId];

        if(player->completeJet.numAliveProjectile <= 0){
            continue;
        }

        for(int i = 0; i < MAX_ALIVE_BULLETS; i++){
            if(player->completeJet.proiettiliInCampo[i].alive == false){
                continue;
            }
            
            disegnaProiettile(&player->completeJet.proiettiliInCampo[i]);

            if(checkIfIsOutOfScreen(player->completeJet.proiettiliInCampo[i].position) == OUT_OF_SCREEN){
                deallocateBullet(&player->completeJet, &player->completeJet.proiettiliInCampo[i]);
            }
        }
    }
}

void drawGameTriangle(Game* game){
    for(int playerId = 0; playerId < game->numPlayer; playerId++){
        if(game->players[playerId]->completeJet.resistenzaAttuale <= 0){
            disegnaTriangolo(&game->players[playerId]->completeJet.triangolo, GRAY);
        }else{
            switch (playerId)
            {
            case 0:
                disegnaTriangolo(&game->players[playerId]->completeJet.triangolo, BLUE);
                break;
            case 1:
                disegnaTriangolo(&game->players[playerId]->completeJet.triangolo, GREEN);
                break;
            case 2:
                disegnaTriangolo(&game->players[playerId]->completeJet.triangolo, PURPLE);
                break;
            
            default:
                disegnaTriangolo(&game->players[playerId]->completeJet.triangolo, BLUE);
                break;
            }
        }
    }
}

//modificata dall'ai
void boh(Proiettile* proiettili, int ownerId, Game* game){
    for(int i = 0; i < game->numPlayer; i++){
        if(i != ownerId){
            for(int j = 0; j < MAX_ALIVE_BULLETS; j++){
                Proiettile* bullet = &proiettili[j];
                if(bullet->alive){
                    if(CheckCollisionCircles(game->players[i]->completeJet.position, 10, bullet->position, bullet->size)){
                        game->players[i]->completeJet.resistenzaAttuale -= 10;
                        deallocateBullet(&game->players[ownerId]->completeJet, bullet);
                    }
                }
            }
        }
    }
}

void updateGamePositions(Game* game){
    for(int i = 0; i < game->numPlayer; i++){
        updateComJetPos(&game->players[i]->completeJet);
        updateTrianglePos(&game->players[i]->completeJet.triangolo, game->players[i]->completeJet.speed, game->players[i]->completeJet.position);
        ricarica(&game->players[i]->completeJet);

        for(int bullet = 0; bullet < MAX_ALIVE_BULLETS; bullet++){
            Proiettile* projectile = &game->players[i]->completeJet.proiettiliInCampo[bullet];
            if(projectile->alive){
                updateBulletPos(projectile);
            }
        }

        for(int missles = 0; missles < MAX_ALIVE_MISSLES; missles++){
            Missle* missle = &game->players[i]->completeJet.missiliInCampo[missles];
            if(missle->alive){
                missle->ttl -= GetFrameTime() * 1000.0f;
                if(missle->ttl <= 0){
                    deallocateMissle(&game->players[i]->completeJet, missle);
                    continue;
                }

                updateMisslePos(missle);
                if(checkMissleHit(missle)){
                    if(i == 0){
                        game->players[1]->completeJet.resistenzaAttuale -= missle->damage;
                    }else if(i == 1){
                        game->players[0]->completeJet.resistenzaAttuale -= missle->damage;
                    }

                    deallocateMissle(&game->players[i]->completeJet, missle);
                }
            }
        }
    }
}

char checkIfIsOutOfScreen(Vector2 position){
    if(position.x < 0 || position.x > SCREEN_WIDTH || position.y < 0 || position.y > SCREEN_HEIGHT)
        return OUT_OF_SCREEN;

    return 0;
}

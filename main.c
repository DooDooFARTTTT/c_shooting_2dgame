#include "raylib.h"
#include "player/player.h"
#include "bullet/bullet.h"
#include "missle/missle.h"
#include "completeJet/completeJet.h"
#include "completeJet/jet.h"
#include "geometry/triangle.h"
#include "jetParts/jetParts.h"
#include "game/game.h"

#include <stdlib.h>

#define FRONT 1
#define BACKWARD -1
#define OUT_OF_SCREEN 67
#define PLAYER 0
#define RESET_INCOHERENCE 104

/*

void builCompleteJetNemicoPtr(char *name, CompleteJet *c_jet, Engine *e, Airframe *a, Gun *g, Wings *w, int offset_x, int offset_y){
    //COMPONENTI DEL JET
    strcpy(c_jet->j->name, name);
    c_jet->j->engine = e;
    c_jet->j->airframe = a;
    c_jet->j->gun = g;
    c_jet->j->wings = w;

    float peso = c_jet->j->engine->peso + c_jet->j->airframe->peso + c_jet->j->gun->peso + c_jet->j->wings->peso;

    //DATI DEL JET
    c_jet->peso = peso;
    c_jet->direzione_degree = START_DIRECTION;
    c_jet->speed.x = 0;
    c_jet->speed.y = 0;
    c_jet->position.x = screenWidth / 2 - offset_x;
    c_jet->position.y = screenHeight / 2 - offset_y;
    c_jet->accellerazione_per_frame =  8.0f * (c_jet->j->engine->potenza / c_jet->peso);
    c_jet->stall_speed = c_jet->peso / 15;
    c_jet->numero_proiettili_in_campo = 0;
    c_jet->resistenza_tot = c_jet->j->engine->resistenza + c_jet->j->airframe->resistenza + c_jet->j->wings->resistenza;
    c_jet->resistenza_attuale = c_jet->resistenza_tot;
}
*/


/*
void inizializzaTriangleNemico(CompleteJet *c_jet, Triangolo *t, int size, float offset_x, float offset_y){
    t->vertice_assoluto.x = c_jet->position.x - offset_x;
    t->vertice_assoluto.y = c_jet->position.y - size - offset_y;

    t->base_sx_assoluto.x = c_jet->position.x - size - offset_x;
    t->base_sx_assoluto.y = c_jet->position.y + size - offset_y;

    t->base_dx_assoluto.x = c_jet->position.x + size - offset_x;
    t->base_dx_assoluto.y = c_jet->position.y + size - offset_y;

    t->vertice_relativo.x = t->vertice_assoluto.x;
    t->vertice_relativo.y = t->vertice_assoluto.y;

    t->base_sx_relativo.x = t->base_sx_assoluto.x;
    t->base_sx_relativo.y = t->base_sx_assoluto.y;

    t->base_dx_relativo.x = t->base_dx_assoluto.x;
    t->base_dx_relativo.y = t->base_dx_assoluto.y;
}*/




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

char checkInVita(CompleteJet *c_jet){
    if(c_jet->resistenzaAttuale <= 0)
        return 1;

    return 0;
}

/*
//stampa
char per_colpire(CompleteJet *aereo_puntato, Proiettile *p){
    Vector2 predizione_posizione;
    predizione_posizione.x = p->position.x;
    predizione_posizione.y = p->position.y;
    float coseno = cos(conversioneInRadianti(p->direction_degree));
    float seno = sin(conversioneInRadianti(p->direction_degree));
    
    while((predizione_posizione.x < screenWidth && predizione_posizione.x > 0) && (predizione_posizione.y < screenHeight && predizione_posizione.y > 0)){
        predizione_posizione.x += -(2 * coseno);
        predizione_posizione.y += -(2 * seno);
        if(CheckCollisionCircles(aereo_puntato->position, 10, predizione_posizione, 5)){
            DrawText("in mira", 20, 330, 30, RED);
            return 1;
        }
    }
    return 0;
}

void spostati_se_bersagliato(CompleteJet *c_nemico_jet, Proiettile *p){
    if(per_colpire(c_nemico_jet, p) == 1){
        accellera(c_nemico_jet);
    }
}*/


int main(){
    InitWindow(900, 560, "raylib [core] example - basic window");
    SetTargetFPS(FPS);

    MissleType aim9  = {0};
    buildMissleType(&aim9, 120, 30, 140, 40, 2, 12000, BLUE);

    Engine fast1 = {70, 90, 25, 3000, BLUE, SKYBLUE};
    Wings wings1 = {25, 40, 30, 35, 90};
    Airframe dog1 = {45, 25, 90, 10, 200};
    Gun splatter = {15, 20, 4, 100, 500};
    
    Engine fast_cheat = {70, 90, 25, 20000, ORANGE, WHITE};
    Wings wings_cheat = {25, 40, 30, 85, 150};
    Airframe dog_cheat = {45, 25, 90, 5, 20};
    MissleLauncher dogLauncher = {0};
    buildMissleLauncher(&dogLauncher, 10, 10, 10, &aim9, 5000);
    Gun splatter_cheat = {15, 20, 40, 100, 200};


    Player *player1 = buildPlayer("Lore");
    player1->completeJet = builCompleteJet(buildJet(&fast_cheat, &dog_cheat, &splatter_cheat, &dogLauncher, &wings_cheat), buildTriangle((Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2}, 10), 0, 0);

    Player *player2 = buildPlayer("Andi");
    player2->completeJet = builCompleteJet(buildJet(&fast_cheat, &dog_cheat, &splatter_cheat, &dogLauncher, &wings_cheat), buildTriangle((Vector2){SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 30}, 10), 0, 30);

    Game game = {0};
    game.curretMaxPlayer = 2;
    addPlayer(&game, player1);
    addPlayer(&game, player2);
    spawnPlayer(&game);
    
    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(BLACK);
            if(player1->completeJet.resistenzaAttuale > 0){
                if(IsKeyDown(KEY_S)) {rallenta(&player1->completeJet); player1->completeJet.airBraking = true;}
                if(IsKeyDown(KEY_W)) {accellera(&player1->completeJet); showEngineFlames(&player1->completeJet);}
                if(IsKeyDown(KEY_D)) virare(&player1->completeJet, &player1->completeJet.triangolo, 1);
                if(IsKeyDown(KEY_A)) virare(&player1->completeJet, &player1->completeJet.triangolo, -1);
                if(IsKeyDown(KEY_SPACE)) {sparaProiettile(&player1->completeJet); /* DrawText(TextFormat("n.b: %d", player1->completeJet.numAliveProjectile), 20, 300, 30, YELLOW); */}
                if(IsKeyDown(KEY_LEFT_SHIFT)) sparaMissile(&player1->completeJet, &player2->completeJet.position);
            }

            if(player2->completeJet.resistenzaAttuale > 0){
                if(IsKeyDown(KEY_KP_5)) {rallenta(&player2->completeJet); player2->completeJet.airBraking = true;} 
                if(IsKeyDown(KEY_KP_8)) {accellera(&player2->completeJet); showEngineFlames(&player2->completeJet);}
                if(IsKeyDown(KEY_KP_6)) virare(&player2->completeJet, &player2->completeJet.triangolo, 1);
                if(IsKeyDown(KEY_KP_4)) virare(&player2->completeJet, &player2->completeJet.triangolo, -1);
                if(IsKeyDown(KEY_KP_0)){sparaProiettile(&player2->completeJet); /* DrawText(TextFormat("n.b: %d", player2->completeJet.numAliveProjectile), 20, 300, 30, YELLOW); */}
                if(IsKeyDown(KEY_KP_ENTER)) sparaMissile(&player2->completeJet, &player1->completeJet.position);
            }

            if(IsKeyDown(KEY_R))resetta_gioco(&game);

            updateGamePositions(&game);
            bulletCollisions(&game);
            drawGameBullets(&game);
            drawGameMissles(&game);
            drawGameTriangle(&game);
            showHUDs(&game);
            
            if(player1->completeJet.resistenzaAttuale <= 0){
                explodePlayer(player1, &player1->explosionProgress);
                if(player1->explosionProgress >= EXPLODE_DURATION_MS){
                    player1->completeJet.speed.x /= 1.02f;
                    player1->completeJet.speed.y /= 1.02f;
                }
            }

            if(player2->completeJet.resistenzaAttuale <= 0){
                explodePlayer(player2, &player2->explosionProgress);
                if(player2->explosionProgress >= EXPLODE_DURATION_MS){
                    player2->completeJet.speed.x /= 1.02f;
                    player2->completeJet.speed.y /= 1.02f;
                }
            }
            

            showHUDs(&game);



            /*solo per debugging
            //DrawText(TextFormat("E_hp: %d", c_nemico_jet_ptr->resistenza_attuale), 450, 10, 30, RED);
            DrawText(TextFormat("Y pos: %.2f", player1->completeJet.position.y), 20, 10, 30, RED);
            DrawText(TextFormat("X pos: %.2f", player1->completeJet.position.x), 20, 40, 30, RED);
            DrawText(TextFormat("Y spd: %.2f", player1->completeJet.speed.y), 20, 70, 30, GREEN);
            DrawText(TextFormat("X spd: %.2f", player1->completeJet.speed.x), 20, 100, 30, GREEN);
            DrawText(TextFormat("P2 hp: %d/%d", player2->completeJet.resistenzaAttuale, player2->completeJet.resistenzaTot), 50, 200, 30, PURPLE);
            DrawText(TextFormat("%.2f", player1->completeJet.weight), 20, SCREEN_HEIGHT - 20, 30, ORANGE);
            drawTotSpeed(&player1->completeJet);*/
            player1->completeJet.airBraking = false;
            player2->completeJet.airBraking = false;
        EndDrawing();
        //----------------------------------------------------------------------------------
    }
    

    CloseWindow();
    
    return 0;
}
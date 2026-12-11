#include "player.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

Player* buildPlayer(char* name){
    Player *newPlayer = (Player*)malloc(sizeof(Player));

    if(newPlayer == NULL){
        return NULL;
    }

    strcpy(newPlayer->name, name);

    newPlayer->explosionProgress = 0;
    return newPlayer;
}



void showPlayerStats(Player* player, int offsetX, int offsetY, bool airBrakesOn){
    const int fontSize = 22;
    const int downSpace = fontSize + 3;

    int totSpeed = player->completeJet.speed.x * player->completeJet.speed.x + player->completeJet.speed.y * player->completeJet.speed.y;
    DrawRectangle(SCREEN_WIDTH / 2 - offsetX, SCREEN_HEIGHT - 120 - offsetY, 225, 120, RED);
    DrawRectangle(SCREEN_WIDTH / 2 - offsetX + 5, SCREEN_HEIGHT - 110 - 5  - offsetY, 215, 110, BLACK);
    drawPlayerSpeed(&player->completeJet, SCREEN_WIDTH / 2 - offsetX + 8,  SCREEN_HEIGHT - 120 - offsetY + 8, fontSize);

    if(player->completeJet.jet.gun.ricarica_rimasta <= 0){
        DrawText("Ready", SCREEN_WIDTH / 2 - offsetX + 8,  SCREEN_HEIGHT - 120 + 8 + downSpace, fontSize, GREEN);
    }else{
        DrawText(TextFormat("reload: %.0fms", player->completeJet.jet.gun.ricarica_rimasta), SCREEN_WIDTH / 2 - offsetX + 8, SCREEN_HEIGHT - 120 - offsetY + 8 + downSpace, fontSize, RED);
    }

    if(airBrakesOn){
        DrawText("brakes: ON", SCREEN_WIDTH / 2 - offsetX + 8, SCREEN_HEIGHT - 120 - offsetY + 8 + downSpace * 2, fontSize, RED);
    }else{
        DrawText("brakes: OFF", SCREEN_WIDTH / 2 - offsetX + 8, SCREEN_HEIGHT - 120 - offsetY + 8 + downSpace * 2, fontSize, GREEN);
    }

    drawPlayerLifePoint(player, SCREEN_WIDTH / 2 - offsetX + 8, SCREEN_HEIGHT - 120 - offsetY + 8 + downSpace * 3, fontSize);


    /*
    DrawText(TextFormat("Y pos: %.2f", player1->completeJet.position.y), 20, 10, 30, RED);
            DrawText(TextFormat("X pos: %.2f", player1->completeJet.position.x), 20, 40, 30, RED);
            DrawText(TextFormat("Y spd: %.2f", player1->completeJet.speed.y), 20, 70, 30, GREEN);
            DrawText(TextFormat("X spd: %.2f", player1->completeJet.speed.x), 20, 100, 30, GREEN);
            DrawText(TextFormat("P2 hp: %d/%d", player2->completeJet.resistenzaAttuale, player2->completeJet.resistenzaTot), 50, 200, 30, PURPLE);
            DrawText(TextFormat("%.2f", player1->completeJet.weight), 20, SCREEN_HEIGHT - 20, 30, ORANGE);
            drawTotSpeed(&player1->completeJet);*/
}

void drawPlayerSpeed(CompleteJet *c_jet, int offsetX, int offsetY, int fontSize){
    float tot_speed = sqrt((c_jet->speed.x * c_jet->speed.x) + (c_jet->speed.y * c_jet->speed.y));

    if(tot_speed <= c_jet->stallSpeed)
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, MAROON);
    else if(tot_speed <= c_jet->jet.wings.perfect_turn_speed * 0.55)
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, RED);
    else if(tot_speed <= c_jet->jet.wings.perfect_turn_speed * 0.80)
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, ORANGE);
    else if(tot_speed > c_jet->jet.wings.perfect_turn_speed * 0.80 && tot_speed < c_jet->jet.wings.perfect_turn_speed * 0.95 )
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, YELLOW);
    else if(tot_speed >= c_jet->jet.wings.perfect_turn_speed * 0.95 && tot_speed <= c_jet->jet.wings.perfect_turn_speed * 1.05)
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, GREEN);
    else if(tot_speed > c_jet->jet.wings.perfect_turn_speed * 1.05)
        DrawText(TextFormat("spd: %.1f",tot_speed), offsetX, offsetY, fontSize, BLUE);
}

void drawPlayerLifePoint(Player* player, int offsetX, int offsetY, int fontSize){
    float currentHP = player->completeJet.resistenzaAttuale;
    float maxHP = player->completeJet.resistenzaTot;

    float percentuale = currentHP / maxHP * 100;

    if(percentuale == 100){
        DrawText(TextFormat("HP: %.0f", percentuale), offsetX, offsetY, fontSize, BLUE);
    }else if(percentuale >= 80){
        DrawText(TextFormat("HP: %.0f", percentuale), offsetX, offsetY, fontSize, GREEN);
    }else if(percentuale >= 50){
        DrawText(TextFormat("HP: %.0f", percentuale), offsetX, offsetY, fontSize, YELLOW);
    }else if(percentuale >= 30){
        DrawText(TextFormat("HP: %.0f", percentuale), offsetX, offsetY, fontSize, ORANGE);
    }else if(percentuale >= 1){
        DrawText(TextFormat("HP: %.0f", percentuale), offsetX, offsetY, fontSize, RED);
    }else{
        DrawText("Destroyed", offsetX, offsetY, fontSize, RED);
    }
}

void explodePlayer(Player* player, float *animationProgress){
    if(*animationProgress >= EXPLODE_DURATION_MS){
        return;
    }
    float fps = (float)GetFPS();
    float msPerFrame = (1000 / fps);
    *animationProgress += msPerFrame;

    float explosionRadius = EXPLOSION_RADIUS * (0.04f + 0.96f * (*animationProgress) / 1000);
   
    DrawCircle(player->completeJet.position.x, player->completeJet.position.y, explosionRadius, RED);
    //DrawText(TextFormat("size: %d", &explosionRadius), 50, 200, 30, PURPLE);
}
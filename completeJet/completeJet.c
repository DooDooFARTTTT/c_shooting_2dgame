#include "completeJet.h"
#include "..\geometry/triangle.h"
#include "..\jetParts/jetParts.h"
#include "..\phisic/phisic.h"
#include <math.h>

CompleteJet builCompleteJet(Jet jet, Triangolo triangolo, int offsetX, int offsetY){
    CompleteJet c_jet = {0};
    //COMPONENTI DI COMPLETED JET
    c_jet.jet = jet;
    c_jet.triangolo = triangolo;

    //DATI DI COMPLETED JET
    c_jet.speed.x = 0;
    c_jet.speed.y = 0;
    c_jet.position.x = SCREEN_WIDTH / 2 - offsetX;
    c_jet.position.y = SCREEN_HEIGHT / 2 - offsetY;
    c_jet.weight = jet.engine.peso + jet.airframe.peso + jet.gun.peso + jet.wings.peso;;
    c_jet.accPerFrame =  8.0f * (jet.engine.potenza / c_jet.weight);
    c_jet.stallSpeed = c_jet.weight / 15;
    c_jet.directionDegree = START_DIRECTION;
    c_jet.numAliveProjectile = 0;
    c_jet.numAliveMissles = 0;
    c_jet.resistenzaTot = jet.engine.resistenza + jet.airframe.resistenza + jet.wings.resistenza;
    c_jet.resistenzaAttuale = c_jet.resistenzaTot;
    c_jet.airBraking = false;

    return c_jet;
}

void sparaProiettile(CompleteJet *c_jet){
    if(c_jet->jet.gun.ricarica_rimasta > 0){
        return;
    }

    if(c_jet->numAliveProjectile > MAX_ALIVE_BULLETS){
        //DrawText("max ammo", 20, 300, 30, BLUE);
        return;
    }

    for(int i = 0; i < MAX_ALIVE_BULLETS; i++){
        if(c_jet->proiettiliInCampo[i].alive == false){
            BuildProiettile(&c_jet->proiettiliInCampo[i], c_jet->directionDegree, c_jet->speed, c_jet->position);

            c_jet->numAliveProjectile++;
            c_jet->jet.gun.ricarica_rimasta = (60 / c_jet->jet.gun.firerate) * 1000;
            break;
        }
    }
}

void deallocateBullet(CompleteJet* c_jet, Proiettile *proiettile){
    proiettile->alive = false;
    proiettile->directionDegree = 0;
    proiettile->position = (Vector2){0, 0};
    proiettile->size = 0;
    proiettile->speed = (Vector2){0, 0};

    c_jet->numAliveProjectile = c_jet->numAliveProjectile - 1;
}

void virare(CompleteJet *c_jet, Triangolo* triangolo, int verso){
    float x_speed = c_jet->speed.x;
    float y_speed = c_jet->speed.y;
    float tot_speed = sqrt((x_speed * x_speed) + (y_speed * y_speed));

    if(tot_speed <= c_jet->stallSpeed)
        return;


    float ratio = (c_jet->jet.wings.perfect_turn_speed * 100) / tot_speed;
    ratio = fabs((ratio - 100) / 100) + 1;



    float degreeRotated = (c_jet->jet.wings.turn_capability / ratio) / 15;

    if(verso == 1)
        c_jet->directionDegree += degreeRotated;
    else
        c_jet->directionDegree -= degreeRotated;

    c_jet->speed = gognometricSpeedRecalc(c_jet->directionDegree, tot_speed);
    c_jet->speed.x *= 1 - degreeRotated / (FPS * 1);
    c_jet->speed.y *= 1 - degreeRotated / (FPS * 1);
    rotate_triangolo(triangolo, c_jet->position, c_jet->directionDegree);

    //DrawText(TextFormat("Turn capacity: %.4f", degreeRotated), 20, 220, 30, PURPLE);
}

void ricarica(CompleteJet *c_jet){
    if(c_jet->jet.gun.ricarica_rimasta > 0)
        c_jet->jet.gun.ricarica_rimasta -= 1000 / FPS;
    
    if(c_jet->jet.missleLauncher.ricaricaRimasta > 0)
        c_jet->jet.missleLauncher.ricaricaRimasta -= 1000 / FPS;    
}

//dati i due vettori per riferimento, e la direzione del jet, determina l'accellerazione per i due vettori
//e li moltiplica per il cos "x" e il sin "y" basato sulla conversione in radianti della direzione degree.
//il tutto diviso per il numero di FPS
void accellera(CompleteJet *c_jet){
    float tot_speed = sqrt((c_jet->speed.x * c_jet->speed.x) + (c_jet->speed.y * c_jet->speed.y));

    float accellerazione = calcAccelleration(c_jet->accPerFrame, c_jet->jet.airframe.aereodinamicita, tot_speed);

    c_jet->speed.x -= accellerazione * cos(c_jet->directionDegree * DEG2RAD) / FPS;
    c_jet->speed.y -= accellerazione * sin(c_jet->directionDegree * DEG2RAD) / FPS;
}

void rallenta(CompleteJet *c_jet){
    c_jet->speed.x -= calcolaResistenza(c_jet->speed.x, c_jet->jet.airframe.aereodinamicita) / (c_jet->jet.airframe.aereofreno / 2);
    c_jet->speed.y -= calcolaResistenza(c_jet->speed.y, c_jet->jet.airframe.aereodinamicita) / (c_jet->jet.airframe.aereofreno / 2);
}

void drawTotSpeed(CompleteJet *c_jet){
    float tot_speed = sqrt((c_jet->speed.x * c_jet->speed.x) + (c_jet->speed.y * c_jet->speed.y));

    if(tot_speed <= c_jet->stallSpeed)
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, MAROON);
    else if(tot_speed <= c_jet->jet.wings.perfect_turn_speed * 0.55)
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, RED);
    else if(tot_speed <= c_jet->jet.wings.perfect_turn_speed * 0.80)
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, ORANGE);
    else if(tot_speed > c_jet->jet.wings.perfect_turn_speed * 0.80 && tot_speed < c_jet->jet.wings.perfect_turn_speed * 0.95 )
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, YELLOW);
    else if(tot_speed >= c_jet->jet.wings.perfect_turn_speed * 0.95 && tot_speed <= c_jet->jet.wings.perfect_turn_speed * 1.05)
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, GREEN);
    else if(tot_speed > c_jet->jet.wings.perfect_turn_speed * 1.05)
        DrawText(TextFormat("spd: %.1f",tot_speed), 20, 190, 30, BLUE);
}

void updateComJetPos(CompleteJet* c_jet){
    c_jet->position.x += c_jet->speed.x / FPS;
    c_jet->position.y += c_jet->speed.y / FPS;
}

void SonicBoom(CompleteJet* c_jet){
    float totSpeed = sqrt(c_jet->speed.x * c_jet->speed.x + c_jet->speed.y + c_jet->speed.y);
    /*if(totSpeed >= 330){
        DrawRectangle(c_jet->position)
    }*/
}

void showEngineFlames(CompleteJet* c_jet){
    int offset = 14;
    int smallerOffset = 10;
    int size = 8;
    int smallerSize = 4;

    Vector2 flamesPos = (Vector2){c_jet->position.x + offset * cos(c_jet->directionDegree * DEG2RAD), c_jet->position.y + offset * sin(c_jet->directionDegree * DEG2RAD)};
    Triangolo flame = buildTriangle(flamesPos, size);
    rotate_triangolo(&flame, flamesPos, c_jet->directionDegree + 180);
    disegnaTriangolo(&flame, c_jet->jet.engine.outerFlameColor);

    Vector2 smallFlamePos = (Vector2){c_jet->position.x + smallerOffset * cos(c_jet->directionDegree * DEG2RAD), c_jet->position.y + smallerOffset * sin(c_jet->directionDegree * DEG2RAD)};
    Triangolo smallFlame = buildTriangle(smallFlamePos, smallerSize);
    rotate_triangolo(&smallFlame, smallFlamePos, c_jet->directionDegree + 180);
    disegnaTriangolo(&smallFlame, c_jet->jet.engine.innerFlameColor);
}

void sparaMissile(CompleteJet* c_jet, Vector2* targetPos){
    if(c_jet->jet.missleLauncher.ricaricaRimasta > 0){
        return;
    }

    if(c_jet->numAliveMissles > MAX_ALIVE_MISSLES){
        return;
    }

    for(int i = 0; i < MAX_ALIVE_MISSLES; i++){
        if(!c_jet->missiliInCampo[i].alive && !c_jet->missiliInCampo[i].exploding){
            buildMissle(&c_jet->missiliInCampo[i], &c_jet->jet.missleLauncher.missleType , c_jet->directionDegree, c_jet->speed, c_jet->position, targetPos);

            c_jet->missiliInCampo[i].alive == true;
            c_jet->numAliveMissles++;
            c_jet->jet.missleLauncher.ricaricaRimasta = c_jet->jet.missleLauncher.tempoRicarica;
            break;
        }
    }
}

void deallocateMissle(CompleteJet* c_jet, Missle *missle){
    if(missle->alive){
        c_jet->numAliveMissles--;
    }

    missle->alive = false;
    missle->exploding = true;
    missle->animationProgress = 0;
}
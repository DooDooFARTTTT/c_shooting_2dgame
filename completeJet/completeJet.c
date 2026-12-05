#include "completeJet.h"
#include "..\geometry/triangle.h"
#include "..\jetParts/jetParts.h"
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
    ricalcolo_gognometrico_velocita(c_jet, tot_speed);
    c_jet->speed.x *= 1 - degreeRotated / (FPS * 1);
    c_jet->speed.y *= 1 - degreeRotated / (FPS * 1);
    rotate_triangolo(triangolo, c_jet->position, c_jet->directionDegree);

    //DrawText(TextFormat("Turn capacity: %.4f", degreeRotated), 20, 220, 30, PURPLE);
}

void ricarica(CompleteJet *c_jet){
    if(c_jet->jet.gun.ricarica_rimasta > 0)
        c_jet->jet.gun.ricarica_rimasta -= 1000 / FPS;
    
    //DrawText(TextFormat("ricarica: %.2f",c_jet->jet.gun.ricarica_rimasta), 20, 360, 30, GREEN);
}

//dati i due vettori per riferimento, e la direzione del jet, determina l'accellerazione per i due vettori
//e li moltiplica per il cos "x" e il sin "y" basato sulla conversione in radianti della direzione degree.
//il tutto diviso per il numero di FPS
void accellera(CompleteJet *c_jet){
    float tot_speed = sqrt((c_jet->speed.x * c_jet->speed.x) + (c_jet->speed.y * c_jet->speed.y));

    float accellerazione = calculate_accelleration(c_jet->accPerFrame, c_jet->jet.airframe.aereodinamicita, tot_speed, 0);

    c_jet->speed.x -= accellerazione * cos((conversioneInRadianti(c_jet->directionDegree))) / FPS;
    c_jet->speed.y -= accellerazione * sin((conversioneInRadianti(c_jet->directionDegree))) / FPS;
}

void rallenta(CompleteJet *c_jet){
    c_jet->speed.x -= calcolaResistenza(c_jet->speed.x, c_jet->jet.airframe.aereodinamicita) / (c_jet->jet.airframe.aereofreno / 2);
    c_jet->speed.y -= calcolaResistenza(c_jet->speed.y, c_jet->jet.airframe.aereodinamicita) / (c_jet->jet.airframe.aereofreno / 2);
}

//dato UN VETTORE, l'accellerazione per frame, l'aereodinamica e la velocita, calcolo quanto è l'accellerazione per ogni frame
float calculate_accelleration(float accPerFrame, float aereodinamicita, float speed, char stampa){
    float resistenza = calcolaResistenza(speed, aereodinamicita);

    /*
    if(stampa == 0)
        DrawText(TextFormat("X: %.4f",resistenza), 20, 130, 30, WHITE);
    else
        DrawText(TextFormat("Y: %.4f",resistenza), 20, 160, 30, WHITE);
    */
    if(resistenza > 0)
        return accPerFrame - resistenza;
    return accPerFrame + resistenza;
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

void ricalcolo_gognometrico_velocita(CompleteJet *c_jet, float tot_speed){
    float x_speed = -tot_speed * cos((conversioneInRadianti(c_jet->directionDegree)));
    float y_speed = -tot_speed * sin((conversioneInRadianti(c_jet->directionDegree)));
    c_jet->speed.x = x_speed;
    c_jet->speed.y = y_speed;
}

//Data la velocità di UN VETTORE, e il valore aereodinamico dell'airframe di un jet, ritorna un float di resistenza aereodinamica
float calcolaResistenza(float speed, float aereodinamicita){
    return speed * fabs(speed) * (aereodinamicita / 1000.0f);
}

//mi sembra ovvio
static inline double conversioneInRadianti(double degree){
    return (degree * PI) / 180;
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

    Vector2 flamesPos = (Vector2){c_jet->position.x + offset * cos(conversioneInRadianti(c_jet->directionDegree)), c_jet->position.y + offset * sin(conversioneInRadianti(c_jet->directionDegree))};
    Triangolo flame = buildTriangle(flamesPos, size);
    rotate_triangolo(&flame, flamesPos, c_jet->directionDegree + 180);
    disegnaTriangolo(&flame, c_jet->jet.engine.outerFlameColor);

    Vector2 smallFlamePos = (Vector2){c_jet->position.x + smallerOffset * cos(conversioneInRadianti(c_jet->directionDegree)), c_jet->position.y + smallerOffset * sin(conversioneInRadianti(c_jet->directionDegree))};
    Triangolo smallFlame = buildTriangle(smallFlamePos, smallerSize);
    rotate_triangolo(&smallFlame, smallFlamePos, c_jet->directionDegree + 180);
    disegnaTriangolo(&smallFlame, c_jet->jet.engine.innerFlameColor);
}

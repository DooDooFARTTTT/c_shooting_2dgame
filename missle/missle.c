#include "missle.h"
#include "..\phisic/phisic.h"
#include <math.h>

void buildMissleType(MissleType* missleType, float accPerFrame, float turningCapacity, float perfectTurnSpeed, int damage, float aereodinamica, float ttl, Color color){
    missleType->accPerFrame =accPerFrame;
    missleType->turningCapacity = turningCapacity;
    missleType->perfectTurnSpeed = perfectTurnSpeed;
    missleType->damage = damage;
    missleType->aereodinamica;
    missleType->ttl = ttl;
    missleType->colore = color;
}

void buildMissle(Missle* missle, MissleType* missleType, float directionDegree, Vector2 speed, Vector2 position, Vector2* targetPos){
    missle->alive = true;

    //given by the completedJet
    missle->position = position;
    missle->speed = speed;
    missle->targetPos = targetPos;
    missle->directionDegree = directionDegree;

    //given by the missle type
    missle->accPerFrame = missleType->accPerFrame;
    missle->turningCapacity = missleType->turningCapacity;
    missle->perfectTurnSpeed = missleType->perfectTurnSpeed;
    missle->damage = missleType->damage;
    missle->aereodinamica = missleType->aereodinamica;
    missle->ttl = missleType->ttl;

    //parte grafica
    missle->triangolo = buildTriangle(missle->position, 5);
    missle->colore = missleType->colore;
    rotate_triangolo(&missle->triangolo, missle->position, missle->directionDegree);
}

void disegnaMissle(Missle *missle){
    disegnaTriangolo(&missle->triangolo, missle->colore);
}

void accelleraMissle(Missle *missle){
    float tot_speed = sqrt((missle->speed.x * missle->speed.x) + (missle->speed.y * missle->speed.y));

    float accellerazione = calcAccelleration(missle->accPerFrame, missle->aereodinamica, tot_speed);

    missle->speed.x -= accellerazione * cos(missle->directionDegree * DEG2RAD) / FPS;
    missle->speed.y -= accellerazione * sin(missle->directionDegree * DEG2RAD) / FPS;
}

void turnMissle(Missle* missle, int verso){
    Vector2 speed = missle->speed;

    float totSpeed = sqrt((speed.x * speed.x) + (speed.y * speed.y));

    if(totSpeed <= 20)
        return;

    float ratio = (missle->perfectTurnSpeed * 100) / totSpeed;
    ratio = fabs((ratio - 100) / 100) + 1; //?? the hell ho fatto qua

    float degreeRotated = (missle->turningCapacity / ratio) / 15;

    if(verso == 1){
        missle->directionDegree += degreeRotated;
    }else{
        missle->directionDegree -= degreeRotated;
    }
        
    missle->speed = gognometricSpeedRecalc(missle->directionDegree, totSpeed);
    missle->speed.x *= 1 - degreeRotated / (FPS * 1);
    missle->speed.y *= 1 - degreeRotated / (FPS * 1);
    rotate_triangolo(&missle->triangolo, missle->position, missle->directionDegree);
}

void updateMisslePos(Missle *missle){
    accelleraMissle(missle);

    //se la x è negativa allora il target sta a destra emntre che se è positiva sta a sinistra
    //se la y è negativa allora il target sta in basso metnre che se è positiba sta in alto
    Vector2 differenzaPos = {missle->position.x - missle->targetPos->x, missle->position.y - missle->targetPos->y};
    int verso = 0;

    float ipotenusa = sqrt((differenzaPos.x * differenzaPos.x) + (differenzaPos.y * differenzaPos.y));
    float alpha = fabs(differenzaPos.y / ipotenusa);
    float alphaDegree = asin(alpha) * RAD2DEG;
    float targetDegree = 90;
    
    //  +x +y | -x +y
    //        |
    //  -------------
    //        |
    //  +x -y | -x -y

    float actualDegree = fmodf(missle->directionDegree, 360.0f);

    // differenzaPos = missile position - target position
    // alphaDegree = angle measured from the horizontal

    if (differenzaPos.x >= 0 && differenzaPos.y >= 0) {
        targetDegree = alphaDegree;              // target upper-left
    } else if (differenzaPos.x < 0 && differenzaPos.y >= 0) {
        targetDegree = 180.0f - alphaDegree;     // target upper-right
    } else if (differenzaPos.x < 0 && differenzaPos.y < 0) {
        targetDegree = 180.0f + alphaDegree;     // target lower-right
    } else {
        targetDegree = 360.0f - alphaDegree;     // target lower-left
    }

    if(actualDegree < targetDegree){
        turnMissle(missle, 1);
    }else if(actualDegree > targetDegree){
        turnMissle(missle, 0);
    }

    missle->position.x += missle->speed.x / FPS;
    missle->position.y += missle->speed.y / FPS;

    updateTrianglePos(&missle->triangolo, missle->speed, missle->position);
    DrawText(TextFormat("target degree: %.0f", targetDegree), 20, 10, 30, RED);
    DrawText(TextFormat("actualDegree: %.0f", actualDegree), 20, 50, 30, RED);
}

bool checkMissleHit(Missle* missle){
    return CheckCollisionCircles(missle->position, 5, *missle->targetPos, 10);
}
#include "bullet.h"
#include <math.h>

//mi sembra ovvio
static inline double conversioneInRadianti(double degree){
    return (degree * PI) / 180;
}

void BuildProiettile(Proiettile *p, float directionDegree, Vector2 speed, Vector2 position){
    float totSpeed = sqrt(speed.x * speed.x + speed.y * speed.y);

    totSpeed += 280;

    p->directionDegree = directionDegree;
    p->size = STANDARD_BULLET_SIZE;
    p->alive = true;
    p->position.x = position.x;
    p->position.y = position.y;
    p->speed.x = totSpeed * -cos(conversioneInRadianti(directionDegree));
    p->speed.y = totSpeed * -sin(conversioneInRadianti(directionDegree));
}

void disegnaProiettile(Proiettile *proiettile){
    DrawCircle(proiettile->position.x, proiettile->position.y, proiettile->size, RED);
}

void updateBulletPos(Proiettile* proiettile){
    proiettile->position.x += proiettile->speed.x / FPS;
    proiettile->position.y += proiettile->speed.y / FPS;
}

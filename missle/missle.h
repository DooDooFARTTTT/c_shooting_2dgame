#pragma once

#include "raylib.h"
#include "..\geometry/triangle.h"

#define MISSLE_EXPLOSION_MS 250
#define MISSLE_EXPLOSION_RADIUS 14  

typedef struct MissleType{
    float accPerFrame;
    float turningCapacity;
    float perfectTurnSpeed;
    float aereodinamica;
    int damage;

    float ttl;
    Color colore;
}MissleType;

typedef struct Missle{
    Vector2 position;
    Vector2 speed;
    Vector2* targetPos;
    
    float accPerFrame;
    float turningCapacity;
    float perfectTurnSpeed;
    float directionDegree;
    float aereodinamica;
    int damage;

    float ttl;
    float animationProgress;

    Triangolo triangolo;
    Color colore;

    bool alive;
    bool exploding;
}Missle;

void buildMissleType(MissleType* missleType, float accPerFrame, float turningCapacity, float perfectTurnSpeed, int damage, float aereodinamica, float ttl, Color color);
void buildMissle(Missle* missle, MissleType* missleType, float directionDegree, Vector2 speed, Vector2 position, Vector2* targetPos);
void disegnaMissle(Missle *missle);
void updateMisslePos(Missle *missle);
bool checkMissleHit(Missle* missle);
void explodeMissle(Missle* missle);
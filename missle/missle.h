#pragma once

#include "raylib.h"
#include "..\completeJet/completeJet.h"

typedef struct MissleType{
    float accPerFrame;
    float turningCapacity;
    float perfectTurnSpeed;

    float ttl;
}MissleType;

typedef struct Missle{
    Vector2 position;
    Vector2 speed;
    
    float accPerFrame;
    float turningCapacity;
    float perfectTurnSpeed;
    float directionDegree;

    float ttl;
}Missle;

void buildMissleType(MissleType* missleType, float accPerFrame, float turningCapacity, float perfectTurnSpeed, float ttl){
    missleType->accPerFrame =accPerFrame;
    missleType->turningCapacity = turningCapacity;
    missleType->perfectTurnSpeed = perfectTurnSpeed;
    missleType->ttl = ttl;
}

Missle buildMissle(CompleteJet* c_jet, MissleType* missleType){
    Missle newMissle = {0};

    //given by the completedJet
    newMissle.position = c_jet->position;
    newMissle.speed = c_jet->speed;
    newMissle.directionDegree = c_jet->directionDegree;

    //given by the missle type
    newMissle.accPerFrame = missleType->accPerFrame;
    newMissle.turningCapacity = missleType->turningCapacity;
    newMissle.perfectTurnSpeed = missleType->perfectTurnSpeed;
    newMissle.ttl = missleType->ttl;

    return newMissle;
}
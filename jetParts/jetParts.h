#pragma once

#include "raylib.h"
#include "..\missle/missle.h"

typedef struct Wings{
    float peso;
    float costo;
    float resistenza;
    float turn_capability;
    float perfect_turn_speed;
} Wings;

typedef struct Engine{
    float peso;
    float costo;
    float resistenza;
    float potenza;
    Color outerFlameColor;
    Color innerFlameColor;
} Engine;

typedef struct Airframe{
    float peso;
    float costo;
    float resistenza;
    float aereodinamicita;
    float aereofreno;
} Airframe;

typedef struct Gun{
    float peso;
    float costo;
    float damage_per_bullet;
    float munizioni;
    float firerate;
    float ricarica_rimasta;
} Gun;

typedef struct MissleLauncher{
    float peso;
    float costo;
    float munizioni;

    MissleType missleType;
    float tempoRicarica;
    float ricaricaRimasta;
}MissleLauncher;

void buildWings(Wings *wings, float peso, float costo, float resistenza, float turnCapability, float perfectTurnSpd);
void buildEngine(Engine *engine, float peso, float costo, float resistenza, float potenza, Color outerFlameColor, Color innerFlameColor);
void buildAirframe(Airframe *airframe, float peso, float costo, float resistenza, float aereodinamicita, float aereofreno);
void buildGun(Gun *gun, float peso, float costo, float bulletDamage, float ammo, float firerate);
void buildMissleLauncher(MissleLauncher* missLauncher, float peso, float costo, float munizioni, MissleType* MissleType, float tempoRicarica);
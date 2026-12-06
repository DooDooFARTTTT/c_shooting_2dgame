#pragma once

#include "raylib.h"

Vector2 gognometricSpeedRecalc(float directionDegree, float tot_speed);
float calcAccelleration(float accPerFrame, float aereodinamicita, float speed);
float calcolaResistenza(float speed, float aereodinamicita);
#include "phisic.h"
#include <math.h>


Vector2 gognometricSpeedRecalc(float directionDegree, float tot_speed){
    Vector2 recalcSpeed = {0};
    recalcSpeed.x = -tot_speed * cos(directionDegree * DEG2RAD);
    recalcSpeed.y = -tot_speed * sin(directionDegree * DEG2RAD);
    
    return recalcSpeed;
}

//dato UN VETTORE, l'accellerazione per frame, l'aereodinamica e la velocita, calcolo quanto è l'accellerazione per ogni frame
float calcAccelleration(float accPerFrame, float aereodinamicita, float speed){
    float resistenza = calcolaResistenza(speed, aereodinamicita);

    if(resistenza > 0)
        return accPerFrame - resistenza;

    return accPerFrame + resistenza;
}

//Data la velocità di UN VETTORE, e il valore aereodinamico dell'airframe di un jet, ritorna un float di resistenza aereodinamica
float calcolaResistenza(float speed, float aereodinamicita){
    return speed * fabs(speed) * (aereodinamicita / 1000.0f);   //custom phisic btw
}
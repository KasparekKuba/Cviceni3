#pragma once
#include "Motor.h"
#include "Prevodovka.h"

typedef enum {
    OSOBNI_BENZIN,
    OSOBNI_DIESEL,
    MOTORCYCLE
} VehicleType;

typedef struct {
    Motor motor;
    Prevodovka prevodovka;
    char znacka[30];
    char majitel[30];
    VehicleType typ;
} Auto;

void NastartujAuto(Auto* a);
void ChcipniMotor(Auto* a);
void ZaradRychlost(Auto* a, int x);
void PlnejPlyn(Auto* a);
void PlynNaVolno(Auto* a);
float VratAktualniRychlostKMH(Auto* a);
int   VratMaxOtacky(Auto* a);
float VratMaxRychlost(Auto* a);


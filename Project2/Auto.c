#include "Auto.h"
#include <stdio.h>

// pevne dane maximalni rychlosti podle typu
static float MaxSpeedByType(VehicleType t) {
    switch (t) {
    case OSOBNI_BENZIN: return 250.0f;
    case OSOBNI_DIESEL: return 200.0f;
    case MOTORCYCLE:    return 300.0f;
    default: return 250.0f;
    }
}

void NastartujAuto(Auto* a) {
    a->motor.zapnuty = 1;
    printf("Motor nastartovan.\n");
}

void ChcipniMotor(Auto* a) {
    a->motor.zapnuty = 0;
    a->motor.otacky = 0;
    printf("Motor vypnut.\n");
}

int VratMaxOtacky(Auto* a) {
    switch (a->typ) {
    case OSOBNI_BENZIN: return 6000;
    case OSOBNI_DIESEL: return 4000;
    case MOTORCYCLE:    return 12000;
    }
    return 6000;
}

void ZaradRychlost(Auto* a, int x) {
    // motorka nema zpatecku
    if (a->typ == MOTORCYCLE && x < 0) {
        printf("Motorka nema zpatecku!\n");
        return;
    }
    if (x < -1 || x > 6) {
        printf("Neplatny stupen!\n");
        return;
    }

    int current = a->prevodovka.prevodovyStupen;

    // rozjezd jen na 1 nebo 2
    if (current == 0 && (x < 1 || x > 2)) {
        printf("Rozjet se muzes jen na 1 nebo 2.\n");
        return;
    }

    // kontrola skoku max o 1 prevod (nahoru/dolu)
    if (current != 0 && (x - current > 1 || current - x > 1)) {
        printf("Nemuzes preskocit vic jak jeden stupen!\n");
        return;
    }

    a->prevodovka.prevodovyStupen = x;
    printf("Zarazen stupen: %d\n", x);
    printf("Otacky: %d, Rychlost: %.1f km/h\n",
        a->motor.otacky, VratAktualniRychlostKMH(a));
}

void PlnejPlyn(Auto* a) {
    if (!a->motor.zapnuty) {
        printf("Motor je vypnuty!\n");
        return;
    }
    int maxOt = VratMaxOtacky(a);
    a->motor.otacky = (int)(maxOt * 0.8f); // 80 % maxima
    printf("Plnej plyn! Otacky: %d, Rychlost: %.1f km/h\n",
        a->motor.otacky, VratAktualniRychlostKMH(a));
}

void PlynNaVolno(Auto* a) {
    if (a->motor.otacky > 1000) a->motor.otacky -= 1000;
    else a->motor.otacky = 0;
    printf("Otacky: %d, Rychlost: %.1f km/h\n",
        a->motor.otacky, VratAktualniRychlostKMH(a));
}

float VratAktualniRychlostKMH(Auto* a) {
    if (!a->motor.zapnuty) return 0.0f;
    int stupen = a->prevodovka.prevodovyStupen;
    if (stupen == 0) return 0.0f;

    float vmax = MaxSpeedByType(a->typ);
    float gearMax[7] = { 0, 40, 70, 110, 150, 200, vmax };
    float rychlost = (a->motor.otacky / (float)VratMaxOtacky(a)) * gearMax[stupen];

    if (rychlost > gearMax[stupen]) rychlost = gearMax[stupen];
    if (rychlost > vmax) rychlost = vmax;

    // zpatecka (u aut) = zaporna rychlost
    if ((a->typ != MOTORCYCLE) && stupen == -1) {
        rychlost = -(a->motor.otacky / (float)VratMaxOtacky(a)) * 20.0f; // max cca -20
    }

    return rychlost;
}

float VratMaxRychlost(Auto* a) {
    return MaxSpeedByType(a->typ);
}

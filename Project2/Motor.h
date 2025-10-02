#pragma once

typedef struct {
    int objem;
    int pocetValcu;
    int pocetVentilu;
    int otacky;
    int zapnuty;
} Motor;

void Nastartovat(Motor* m);
void Vypnout(Motor* m);
void PridejVykon(Motor* m, int x);
void UberVykon(Motor* m, int x);
int VratAktualniOtacky(Motor* m);


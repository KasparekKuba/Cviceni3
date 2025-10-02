#include <stdio.h>
#include "Motor.h"

void Nastartovat(Motor* m) {
    m->zapnuty = 1;
    m->otacky = 800; // volnobìh
    printf("Motor nastartovan.\n");
}

void Vypnout(Motor* m) {
    m->zapnuty = 0;
    m->otacky = 0;
    printf("Motor vypnut.\n");
}

void PridejVykon(Motor* m, int x) {
    if (m->zapnuty) {
        m->otacky += x;
        printf("Pridano %d otacek. Aktualne: %d\n", x, m->otacky);
    }
}

void UberVykon(Motor* m, int x) {
    if (m->zapnuty) {
        m->otacky -= x;
        if (m->otacky < 800) m->otacky = 800;
        printf("Ubrano %d otacek. Aktualne: %d\n", x, m->otacky);
    }
}

int VratAktualniOtacky(Motor* m) {
    return m->otacky;
}

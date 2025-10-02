#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "Auto.h"

int main() {
    Auto a;

    // vstupni parametry
    printf("Zadej znacku vozidla: ");
    scanf("%s", a.znacka);
    printf("Zadej jmeno majitele: ");
    scanf("%s", a.majitel);

    int typ;
    printf("Vyber typ vozidla (0=benzin, 1=diesel, 2=motorka): ");
    scanf("%d", &typ);
    a.typ = (VehicleType)typ;

    a.motor.otacky = 0;
    a.motor.zapnuty = 0;
    a.prevodovka.prevodovyStupen = 0;

    printf("\nVozidlo: %s, Typ: %s, Max rychlost: %.1f km/h\n",
        a.znacka,
        a.typ == OSOBNI_BENZIN ? "benzin" :
        a.typ == OSOBNI_DIESEL ? "diesel" : "motorka",
        VratMaxRychlost(&a));

    int volba;
    do {
        printf("\n==== MENU ====\n");
        printf("1 - Nastartuj\n");
        printf("2 - Vypni motor\n");
        printf("3 - Zarad rychlost\n");
        printf("4 - Plnej plyn\n");
        printf("5 - Plyn na volno\n");
        printf("6 - Zobraz stav\n");
        printf("0 - Konec\n");
        printf("Volba: ");
        scanf("%d", &volba);

        switch (volba) {
        case 1: NastartujAuto(&a); break;
        case 2: ChcipniMotor(&a); break;
        case 3: {
            int s;
            printf("Zadej stupen (-1=zpatecka, 0=neutral, 1-6): ");
            scanf("%d", &s);
            ZaradRychlost(&a, s);
            break;
        }
        case 4: PlnejPlyn(&a); break;
        case 5: PlynNaVolno(&a); break;
        case 6:
            printf("\n=== STAV VOZIDLA ===\n");
            printf("Znacka: %s, Majitel: %s\n", a.znacka, a.majitel);
            printf("Motor: %s, Otacky: %d/%d\n",
                a.motor.zapnuty ? "zapnuty" : "vypnuty",
                a.motor.otacky, VratMaxOtacky(&a));
            printf("Prevodovka: %d. stupen\n", a.prevodovka.prevodovyStupen);
            printf("Rychlost: %.1f km/h\n", VratAktualniRychlostKMH(&a));
            printf("Max rychlost: %.1f km/h\n", VratMaxRychlost(&a));
            break;
        }
    } while (volba != 0);

    return 0;
}

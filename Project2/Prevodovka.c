#include <stdio.h>
#include "Prevodovka.h"

void ZaradRychlostniStupen(Prevodovka* p, int x) {
    p->prevodovyStupen = x;
    printf("Zarazeno na %d. stupen.\n", x);
}

int VratAktualniRychlostniStupen(Prevodovka* p) {
    return p->prevodovyStupen;
}

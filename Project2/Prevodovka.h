#pragma once
#pragma once

typedef struct {
    int prevodovyStupen;
    int smerOtaceni;   // 1=vpred, -1=zpet, 0=neutral
} Prevodovka;

void ZaradRychlostniStupen(Prevodovka* p, int x);
int VratAktualniRychlostniStupen(Prevodovka* p);

// Recovered from c_area.cpp: Area_fire_set at 0x1e6030, 144 bytes.
// uses Vu0CopyVector (destination as +r) for retail's register order

#ifndef RECOVERED_AREA_FIRE_SET_CPP
#define RECOVERED_AREA_FIRE_SET_CPP

#include "include/vu0.h"

struct AREA_FIRE_TBL {
    sceVu0FVECTOR pos;
    short m10;
    short m12;
    unsigned char _pad_14[0x20 - 0x14];
};

class classCTRL {
public:
    unsigned char _pad_0[0x18];
    unsigned char m18;
    unsigned char m19;
    unsigned char _pad_1a[0x90 - 0x1a];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x270 - 0xa0];
    short m270;
    short m272;
    unsigned char _pad_274[0x380 - 0x274];
    int m380;
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;

void Area_fire_set(AREA_FIRE_TBL* pTbl, unsigned int cnt)
{
    classCTRL* pCtrl2;
    cnt /= sizeof(AREA_FIRE_TBL);
    while (cnt--) {
        pCtrl2 = (classCTRL*)Work_man.malloc(12, 8, 2, 0);
        if (pCtrl2) {
            Vu0CopyVector(pCtrl2->pos, pTbl->pos);
            pCtrl2->m270 = pTbl->m12;
            pCtrl2->m272 = pTbl->m10;
            pTbl++;
            pCtrl2->m18 = 0;
            pCtrl2->m19 = 1;
            pCtrl2->m380 = 0;
        }
    }
}

#endif

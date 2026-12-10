// Recovered from om80.cpp: om80_child_door_set at 0x2992a0, 352 bytes.
// om80_child_door_set: pMod set before RotVectorY, chained m3a0 = m3a4 = 0, 0x780 sub-struct pointer

// om80_child_door_set at 0x2992a0, 352 bytes.

#ifndef RECOVERED_OM80_CHILD_DOOR_SET_CPP
#define RECOVERED_OM80_CHILD_DOOR_SET_CPP

#include "include/vu0.h"

class classWORK_MAN;

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float m40[4];        // +0x40
    unsigned char _pad_50[0x62 - 0x50];
    short m62;           // +0x62
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char m02;    // +0x02
    unsigned char m03;    // +0x03
    unsigned char m04;    // +0x04
    unsigned char m05;    // +0x05
    unsigned char _pad_6[0x1a - 6];
    unsigned char m1a;    // +0x1a
    unsigned char _pad_1b[0x90 - 0x1b];
    float m90[4];         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mB2;            // +0xb2
    unsigned char _pad_b4[0x390 - 0xb4];
    float m390[4];        // +0x390
    short m3a0;           // +0x3a0
    short m3a2;           // +0x3a2
    short m3a4;           // +0x3a4
    unsigned char _pad_3a6[0x780 - 0x3a6];
    struct M780 { unsigned int m0, m4, m8; classOM *mC; } m780; // +0x780
};

extern int DAT_004e69e0 __attribute__((section(".data")));
extern unsigned int DAT_00459e70[] __attribute__((section(".data")));
extern float DAT_0045a370[] __attribute__((section(".data")));
extern char DAT_004a04b0[];

extern "C" void * malloc(classWORK_MAN *, unsigned int, unsigned int,
                         unsigned int, unsigned int);
extern "C" void FUN_00126f60(void *);
extern "C" void RotVectorY(float *, float *, short);

void om80_child_door_set(classOM * pOm)
{
    sceVu0FVECTOR pos;
    classOM * pOf2;
    classMODEL * pMod2;
    classMODEL * pMod;

    pMod2 = (classMODEL *)((char *)pOm + 0x50);

    pOf2 = (classOM *)malloc((classWORK_MAN *)&DAT_004e69e0, 8,
                             pOm->m02, pOm->m03, pOm->m04);
    if (pOf2 == 0) {
        FUN_00126f60((void *)DAT_004a04b0);
    }

    unsigned int idx = DAT_00459e70[pOm->m02];
    pos[0] = *(float *)((char *)DAT_0045a370 + (idx << 7)) * 2.0f;
    pos[2] = 0.0f;
    pos[1] = 0.0f;
    pos[3] = 0.0f;

    pMod = (classMODEL *)((char *)pOf2 + 0x50);
    RotVectorY(pos, pos, pMod2->m62);

    Vu0AddVector(pOf2->m390, pOm->m390, pos);
    Vu0CopyVector(pMod->m40, pOf2->m390);

    pOf2->m3a2 = (short)((pOm->m3a2 + 2048) & 0xfff);
    pOf2->m3a0 = pOf2->m3a4 = 0;
    { classOM::M780 *pw = &pOf2->m780; pw->mC = pOm; }
    pOf2->m1a = (unsigned char)((pOm->m1a & 0x80) | 9);
    pOf2->m05 = (unsigned char)(pOm->m05 + 64);
}

#endif

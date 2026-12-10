// Recovered from om46.cpp: om46_move at 0x313680, 948 bytes.
// om46_move

#ifndef RECOVERED_OM46_MOVE_CPP
#define RECOVERED_OM46_MOVE_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classEFFECT;
class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[3];
    unsigned char mFree3; // +0x1b
    unsigned char _pad_1c[0x90 - 0x1c];
    sceVu0FVECTOR mPos;   // +0x90
    unsigned char _pad_a0[0x240 - 0xa0];
    sceVu0FVECTOR mSpd;   // +0x240
    unsigned char _pad_250[0x270 - 0x250];
    short mTimer0; // +0x270
};

class classRANDOM {
public:
    unsigned int mt[624];           // +0x000
    unsigned int mti;               // +0x9c0
};

extern classRANDOM DAT_00544840;
extern int DAT_004c8a60;

extern "C" void om46_item_wait(classOM *);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" void next_table(classRANDOM *);
extern "C" classEFFECT * Set_all_tbl_efc_obj(unsigned short, classOM *, float *, unsigned char, unsigned char, unsigned int);

inline float rand_float(classRANDOM *pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return 2.3283064e-10f * y;
}

void om46_move(classOM * pOm)
{
    sceVu0FVECTOR ofs;
    sceVu0FVECTOR nor;
    sceVu0FVECTOR hit;

    switch (pOm->mRno2) {
    case 0:
        om46_item_wait(pOm);
        break;
    case 1:
        Adj_scr_floor_height_check((classADJ_SCR_MAN *)&DAT_004c8a60, pOm->mPos, hit, nor);
        Vu0AddVector(pOm->mPos, pOm->mPos, pOm->mSpd);
        pOm->mPos[1] += pOm->mSpd[1];
        pOm->mSpd[1] -= 0.8f;
        if (pOm->mSpd[1] < -100.0f) {
            pOm->mSpd[1] = -100.0f;
        }
        if (pOm->mPos[1] <= hit[1]) {
            pOm->mPos[1] = hit[1];
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    }
    if (--pOm->mFree3 == 0) {
        pOm->mFree3 = 40;
        ofs[0] = 12.5f * (rand_float(&DAT_00544840) - 0.5f);
        ofs[1] = 12.5f * rand_float(&DAT_00544840);
        ofs[2] = 12.5f * (rand_float(&DAT_00544840) - 0.5f);
        ofs[3] = 1.0f;
        Set_all_tbl_efc_obj(19, pOm, ofs, 0, 1, 0x200000);
    }
    pOm->mTimer0++;
}

#endif

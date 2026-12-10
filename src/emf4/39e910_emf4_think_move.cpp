// Recovered from emf4.cpp: emf4_think_move at 0x39e910, 1228 bytes.
// emf4_think_move

#ifndef RECOVERED_EMF4_THINK_MOVE_CPP
#define RECOVERED_EMF4_THINK_MOVE_CPP

#include "include/vu0.h"

class classWEAPON;
class classCHARACTER;

struct EMF4_WORK {
    unsigned char _pad_0[0x10];
    classWEAPON *pWep;             // +0x10
    unsigned char _pad_14[0x1a - 0x14];
    signed char wep_no;            // +0x1a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x270 - 0xb4];
    short mTimer0;                 // +0x270
    unsigned char _pad_272[0x9a0 - 0x272];
    signed char mEmnpc_free[96];   // +0x9a0
};

struct EMF4_FREE {
    float m0;
    unsigned char pad0[4];
    float m8;
    unsigned char pad1[0x18 - 0xc];
    unsigned char m18;
    unsigned char m19;
};

extern int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern "C" float sqrtf(float);
extern "C" classWEAPON * weapon_equip(classEMNPC_EX *, int, int, int, int, void *, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" int Dir_ck(short, short, short);

void emf4_think_move(classEMNPC_EX * pEm, EMF4_FREE * pFree)
{
    int dir;
    int dis;

    switch (pFree->m19) {
    case 0: {
        EMF4_WORK *pWk = (EMF4_WORK *)pEm->mEmnpc_free;
        sceVu0FVECTOR zero = {0.0f, 0.0f, 0.0f, 0.0f};
        unsigned char no;
        if (pWk->wep_no < 0) {
            no = RAND_STEP() & 2;
        } else {
            no = pWk->wep_no ^ 2;
        }
        pWk->wep_no = no;
        pWk->pWep = weapon_equip(pEm, no + 18, 0, 0, 0, 0, -1);
        pEm->mRno2 = 0;
        pEm->mRno3 = 0;
        pEm->mTimer0 = (unsigned int)RAND_STEP() % 120 + 600;
        pFree->m19++;
    }
    case 1:
        pEm->mTimer0--;
        if (pEm->mTimer0 == 0) {
            pFree->m0 = 97250.0f;
            pFree->m8 = 102390.0f;
            pEm->mRno2 = 5;
            pEm->mRno3 = 0;
            pFree->m19++;
        }
        break;
    case 2:
        if (Vu0_distance(pEm->mPos, &pFree->m0) < 10.0f) {
            pFree->m19++;
        }
        break;
    case 3:
        pFree->m0 = (unsigned int)RAND_STEP() % 3000 + 96000;
        pFree->m8 = (unsigned int)RAND_STEP() % 1800 + 100000;
        if (pEm->mRno2 != 5) {
            pEm->mRno2 = 5;
            pEm->mRno3 = 0;
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pFree->m0, pFree->m8);
        dis = sqrtf((pEm->mPos[0] - pFree->m0) * (pEm->mPos[0] - pFree->m0)
                  + (pEm->mPos[2] - pFree->m8) * (pEm->mPos[2] - pFree->m8));
        if (ABS(Dir_diff_get(pEm->mDir_y, dir)) > 1024 || dis < 500.0f) {
            pEm->mRno2 = 2;
            pEm->mRno3 = 0;
            pFree->m19 = 6;
        } else {
            pFree->m19++;
        }
        break;
    case 4:
        if (Vu0_distance(pEm->mPos, &pFree->m0) < 10.0f) {
            pEm->mRno2 = 4;
            pEm->mRno3 = 0;
            pEm->mTimer0 = (unsigned int)RAND_STEP() % 300 + 300;
            pFree->m19++;
        }
        break;
    case 5:
        pEm->mTimer0--;
        if (pEm->mTimer0 == 0) {
            pFree->m19 = 3;
        }
        break;
    case 6:
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pFree->m0, pFree->m8);
        Dir_move(&pEm->mDir_y, dir, 32);
        if ((short)Dir_ck(pEm->mDir_y, dir, 64) == 0) {
            pEm->mRno2 = 5;
            pEm->mRno3 = 0;
            pFree->m19 = 4;
        }
        break;
    }
}

#endif

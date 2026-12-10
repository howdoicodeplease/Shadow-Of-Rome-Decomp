// Recovered from om3d.cpp: om3d_init at 0x3accb0, 300 bytes.

// Recovered from om3d.cpp: om3d_init at 0x3accb0, 300 bytes.
// Sets up object 3d: with no collision handle it goes straight to state
// (1, 2). Otherwise it hides model part 21, registers a 100 x 5 x 100 box
// collision once, sets its timers and life, starts a random 0-15 frame
// timer and starts its sound.

#ifndef RECOVERED_OM3D_INIT_CPP
#define RECOVERED_OM3D_INIT_CPP

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_SCR_PRIM_HANDLE;

class classMODEL {
public:
    void parts_disp_change(int no, int ctrl);
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;        // +0x14
    unsigned char mRno1;        // +0x15
    unsigned char mRno2;        // +0x16
    unsigned char mRno3;        // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel;          // +0x50
    unsigned char _pad_51[0x90 - 0x51];
    sceVu0FVECTOR mPos;         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;               // +0xb2
    unsigned char _pad_b4[0x270 - 0xb4];
    short mTimer0;              // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;              // +0x304
    unsigned char _pad_306[0x380 - 0x306];
    short mLife_max;            // +0x380
    short mLife;                // +0x382
    unsigned char _pad_384[0x76c - 0x384];
    void *mpFree;               // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[32]; // +0x780
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern int DAT_004ec270;

void om3d_snd_manager(classOM *pOm, unsigned char type);

void om3d_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    if (pOm->mpFree == 0) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 2;
        pOm->mRno2 = 0;
        pOm->mRno3 = 0;
    } else {
        pMod->parts_disp_change(0, 21);
        {
            sceVu0FVECTOR rad0 = { -50.0f, 0.0f, -50.0f, 1.0f };
            sceVu0FVECTOR rad1 = { 50.0f, 5.0f, 50.0f, 1.0f };
            unsigned char *pOf = pOm->mOm_free;
            int seed;

            if (pOf[12] == 0) {
                DAT_004c8a60.add_cube_model((classWORK_CORE *)pOm,
                                            (ADJ_SCR_PRIM_HANDLE *)pOm->mpFree, pOm->mPos,
                                            pOm->mDir_y, rad0, rad1, 0, 0);
                pOf[12] = 1;
            }
            pOm->mWeight = 10;
            pOm->mLife_max = 100;
            pOm->mLife = 100;
            seed = DAT_004ec270;
            seed = (seed << 1) + ((unsigned int)seed >> 31) + 1;
            seed ^= 0x873ca9e5;
            DAT_004ec270 = seed;
            pOm->mTimer0 = (seed + 160) & 0xf;
            om3d_snd_manager(pOm, 0);
        }
    }
}

#endif

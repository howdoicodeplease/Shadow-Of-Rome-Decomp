// Recovered from omc2.cpp: omc2_move at 0x3f5250, 924 bytes.
// body nested under the driver checks; Dir_get declared as returning int

// Recovered from omc2.cpp: omc2_move at 0x3f5250, 924 bytes.
// The chariot that rides with its driver (the enemy at +0x514). While the
// driver lives it follows the driver's position and direction, spins the
// two wheels at a speed from the driver's run speed (backwards when moving
// away from the old position), turns the front axle with the driver's turn
// or, when not turning, towards the direction it is moving. The first time
// the driver is running it starts four wheel-dust effects. While the driver's
// motion has an attack sequence the chariot's hit is on and its collision
// boxes are removed once.

#ifndef RECOVERED_OMC2_MOVE_CPP
#define RECOVERED_OMC2_MOVE_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classHIT;
class classMOTION_SPLINE;

struct ADJ_SCR_PRIM_HANDLE {
    char pad0[4];
    int mEntry;                     // +0x4
    char pad1[0xc - 8];
};

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

struct HIT_WORK {
    unsigned char be_flag;
};

struct OMC2_FREE {
    char pad0[8];
    signed char mRemoved;           // +0x8
};

struct _JNT_WK {
    sceVu0FMATRIX mMatrix;          // +0x0
    char pad0[0xe0 - 0x40];
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    char pad0[0x1b - 1];
    unsigned char mDead;            // +0x1b
    char pad1[0x20 - 0x1c];
    unsigned long mCondition;       // +0x20
    char pad2[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    char pad3[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad5[0x73c - 0x220];
    float mSpd;                     // +0x73c
    short mDir_old;                 // +0x740
};

class classOM {
public:
    char pad0[0x17];
    unsigned char mRno3;            // +0x17
    char pad1[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld_pos;         // +0xa0
    char pad2[0xb2 - 0xb0];
    short mB2;                      // +0xb2
    char pad3[0xd0 - 0xb4];
    _JNT_WK *mpJnt;                 // +0xd0
    char pad4[0xe0 - 0xd4];
    float (*mpMatrix)[4];           // +0xe0
    char pad5[0x28c - 0xe4];
    unsigned int m28c;              // +0x28c
    char pad6[0x320 - 0x290];
    unsigned int m320;              // +0x320
    char pad7[0x430 - 0x324];
    char mHit[0x514 - 0x430];       // +0x430 (classHIT)
    classEMNPC_CORE *mpEm;          // +0x514
    char pad8[0x76c - 0x518];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    char pad9[0x780 - 0x770];
    OMC2_FREE mFree;                // +0x780
};

extern float DAT_004941b0[4];
extern float DAT_004941c0[4];
extern float DAT_004941d0[4];
extern float DAT_004941e0[4];
extern float DAT_004941f0[4];
extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" void core_quit(classOM *);
extern "C" void Vu0_make_matrix_Y(float (*)[4], short);
extern "C" void Vu0_make_matrix_X(float (*)[4], short);
extern "C" void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_get(float, float, float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" short Dir_diff_get(short, short);
extern "C" void Set_pckt_smoke(classOM *, float *, int, int, int);
extern "C" int seq_get(classMOTION_SPLINE *, int);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);

void omc2_move(classOM *pOm)
{
    sceVu0FVECTOR vec;
    sceVu0FMATRIX m;
    classEMNPC_CORE *pEm;
    OMC2_FREE *pFree;
    short wspd;
    short rspd;
    short dir;

    pEm = pOm->mpEm;
    pFree = &pOm->mFree;
    if (pEm && !pEm->mDead) {
        if (pEm->mFlag & 8) {
            core_quit(pOm);
        } else {
            pOm->mB2 = pEm->mB2;
            Vu0_make_matrix_Y(m, pOm->mB2);
            sceVu0ApplyMatrix(vec, m, DAT_004941b0);
            sceVu0AddVector(pOm->mPos, pEm->mPos, vec);
            wspd = (short)((short)(FUN_0011f840(pEm->mSpd, 50.0f) * 651.8986206054688f) & 0xfff);
            if (!Dir_ck(pOm->mB2, Dir_get(pOm->mPos[0], pOm->mPos[2], pOm->mOld_pos[0], pOm->mOld_pos[2]), 1024)) {
                wspd = -wspd;
            }
            Vu0_make_matrix_X(m, wspd);
            sceVu0MulMatrix(pOm->mpJnt[4].mMatrix, pOm->mpJnt[4].mMatrix, m);
            sceVu0MulMatrix(pOm->mpJnt[5].mMatrix, pOm->mpJnt[5].mMatrix, m);
            rspd = Dir_diff_get(pEm->mB2, pEm->mDir_old);
            if (rspd) {
                Vu0_make_matrix_Y(m, rspd);
            } else {
                sceVu0FVECTOR dvec = { 0.0f, 0.0f, 1.0f, 0.0f };

                sceVu0ApplyMatrix(vec, pOm->mpMatrix + 8, dvec);
                dir = Dir_diff_get((short)((short)Dir_get(0.0f, 0.0f, vec[0], vec[2]) & 0xfff), pEm->mB2);
                if (dir) {
                    Vu0_make_matrix_Y(m, dir > 0 ? 24 : -24);
                } else {
                    Vu0_make_matrix_Y(m, 0);
                }
            }
            sceVu0MulMatrix(pOm->mpJnt[2].mMatrix, pOm->mpJnt[2].mMatrix, m);
            if (pOm->mRno3 == 0 && (pEm->mCondition & 0x80000000UL)) {
                Set_pckt_smoke(pOm, DAT_004941c0, 3, 0, 1);
                Set_pckt_smoke(pOm, DAT_004941d0, 3, 0, 1);
                Set_pckt_smoke(pOm, DAT_004941e0, 3, 0, 1);
                Set_pckt_smoke(pOm, DAT_004941f0, 3, 0, 1);
                pOm->m320 |= 1;
                pOm->mRno3 = 1;
            }
            if (seq_get(pEm->mpMotion, 0) & 0xc0000000) {
                get_hit_work_adr((classHIT *)pOm->mHit, 0)->be_flag = 1;
                pOm->m28c |= 1;
                if (pFree->mRemoved == 0) {
                    ADJ_SCR_PRIM_HANDLE *pHandle = pOm->mpFree;
                    int i;

                    for (i = 0; i < 2; i++, pHandle++) {
                        if (pHandle->mEntry) {
                            DAT_004c8a60.remove_add_model(pHandle);
                            pHandle->mEntry = 0;
                        }
                    }
                    pFree->mRemoved = 1;
                }
            } else {
                get_hit_work_adr((classHIT *)pOm->mHit, 0)->be_flag = 0;
                pOm->m28c &= ~1;
            }
        }
    }
}

#endif

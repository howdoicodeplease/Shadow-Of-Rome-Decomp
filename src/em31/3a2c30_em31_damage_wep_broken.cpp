// Recovered from em31.cpp: em31_damage_wep_broken at 0x3a2c30, 336 bytes.
// broken-weapon reaction

// Recovered from em31.cpp: em31_damage_wep_broken at 0x3a2c30, 336 bytes.
// State 0 plays the broken-weapon reaction (motion 2692) while invulnerable
// and snaps to the floor below.  State 1 changes to motion 2567 at frame 30,
// and state 2 ends the damage once that motion finishes.

#ifndef RECOVERED_EM31_DAMAGE_WEP_BROKEN_CPP
#define RECOVERED_EM31_DAMAGE_WEP_BROKEN_CPP

#include "include/vu0.h"

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
};

class classADJ_SCR_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classEMNPC_EX {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;
    char pad1[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4c8 - 0x220];
    signed char mJump_flag;
    char pad3[0x4cd - 0x4c9];
    signed char mMuteki_flag;
    char pad4[0x73b - 0x4ce];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;
int Adj_scr_floor_height_check(classADJ_SCR_MAN *pManager, float *pos0, float (*pIs_pos)[4], float (*pNormal)[4]);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void damage_quit(classEMNPC_EX *, int);

void em31_damage_wep_broken(classEMNPC_EX *pEm)
{
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        pEm->mMuteki_flag = -1;
        pEm->mpMotion->frame_set(2692, 64);
        sceVu0CopyVector(vec, pEm->mPos);
        vec[1] += 5.0f;
        if (Adj_scr_floor_height_check(&DAT_004c8a60, vec, &is_pos, &is_norm)) {
            pEm->mPos[1] = is_pos[1];
            pEm->mJump_flag = 0;
        }
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) == 30) {
            pEm->m73b++;
            pEm->mpMotion->frame_set(2567, 64);
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            pEm->mMuteki_flag = 0;
            damage_quit(pEm, 1);
        }
        break;
    }
}

#endif

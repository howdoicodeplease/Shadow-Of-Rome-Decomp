// Recovered from em31.cpp: em31_special_fall at 0x3a4d10, 424 bytes.
// fall from a height and land

// Recovered from em31.cpp: em31_special_fall at 0x3a4d10, 424 bytes.
// A fall from a height: state 0 starts the falling motion with gravity -0.5.
// State 1 falls until it reaches the floor below its previous height, then
// stops and plays the landing motion 2741; state 2 clears the shared attack
// state when that motion ends.

#ifndef RECOVERED_EM31_SPECIAL_FALL_CPP
#define RECOVERED_EM31_SPECIAL_FALL_CPP

#include "include/vu0.h"

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
};

class classADJ_SCR_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    char pad0[0x34 - 4];
    int m34;
};

class classWEAPON {
public:
    char pad0[0xe0];
    char *me0;
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x20 - 3];
    unsigned long long m20;
    char pad2[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    sceVu0FVECTOR mOld_pos;
    char pad3[0xb2 - 0xb0];
    short mB2;
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x240 - 0x220];
    sceVu0FVECTOR mSpd;
    sceVu0FVECTOR mAcc;
    char pad5b[0x4c8 - 0x260];
    signed char mJump_flag;
    char pad6[0x51c - 0x4c9];
    classWEAPON *mpWeapon;
    char pad7[0x71d - 0x520];
    unsigned char m71d;
    char pad8[0x73b - 0x71e];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void func_1b9b10(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Dir_move(short *, short, short);
extern "C" void func_1b9920(classEMNPC_CORE *);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_chain_efc(float *);
extern "C" void Set_hit_particle(float *);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);

void em31_special_fall(classEMNPC_CORE *pEm)
{
    sceVu0FVECTOR oldvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        pEm->mJump_flag = 2;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(0x1e14bc, 0x40000);
        pEm->mSpd[1] = 0.0f;
        pEm->mAcc[1] = -0.5f;
        break;
    case 1:
        pEm->mPos[1] += pEm->mSpd[1];
        pEm->mSpd[1] += pEm->mAcc[1];
        sceVu0CopyVector(oldvec, pEm->mPos);
        oldvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag && Adj_scr_floor_height_check_main(&DAT_004c8a60, oldvec, pEm->mPos, &is_pos, &is_norm)) {
            pEm->m73b++;
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
            pEm->mpMotion->m34 &= ~8;
            pEm->mSpd[0] = pEm->mSpd[1] = pEm->mSpd[2] = 0.0f;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2741, 0x40000);
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f4c->m8 = 0;
        break;
    }
}

#endif

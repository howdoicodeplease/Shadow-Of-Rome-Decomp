// Recovered from em31.cpp: em31_special_terrace_fall at 0x3a6a90, 544 bytes.
// jump down from the terrace

// Recovered from em31.cpp: em31_special_terrace_fall at 0x3a6a90, 544 bytes.
// A jump down from the terrace: state 0 shouts and starts the jump motion
// for the terrace side (2755 or 2739).  State 1 turns to face away from the
// terrace object, lands on the floor below its previous height, and clears
// the shared attack and terrace state when the motion ends.  The hit-guard
// bits follow the invulnerable flag every frame.

#ifndef RECOVERED_EM31_SPECIAL_TERRACE_FALL_CPP
#define RECOVERED_EM31_SPECIAL_TERRACE_FALL_CPP

#include "include/vu0.h"

struct TERRACE {
    char pad0[2];
    unsigned char m2;
    char pad1[3];
    short m6;
};

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
    char pad3[0x20 - 0x16];
    TERRACE *m20;
    char pad4[0x45 - 0x24];
    unsigned char m45;
    char pad5[0x48 - 0x46];
    unsigned char m48;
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
    char pad5[0x4c8 - 0x220];
    signed char mJump_flag;
    char pad6[0x4cd - 0x4c9];
    signed char mMuteki_flag;
    char pad7[0x730 - 0x4ce];
    signed char m730;
    char pad8[0x73b - 0x731];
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

void em31_special_terrace_fall(classEMNPC_CORE *pEm)
{
    sceVu0FVECTOR oldvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        pEm->mJump_flag = 1;
        se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
        com_wep_ex_motion_set(pEm, 0, 0);
        switch (DAT_004b1f4c->m20->m2) {
        case 1:
        case 2:
            pEm->mpMotion->frame_set(2755, 64);
            break;
        case 3:
        case 4:
            pEm->mpMotion->frame_set(2739, 64);
            break;
        }
    case 1:
        pEm->mpMotion->m34 |= 8;
        pEm->m730 |= 7;
        Dir_move(&pEm->mB2, (DAT_004b1f4c->m20->m6 + 2048) & 0xfff, 128);
        sceVu0CopyVector(oldvec, pEm->mPos);
        oldvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag && Adj_scr_floor_height_check_main(&DAT_004c8a60, oldvec, pEm->mPos, &is_pos, &is_norm)) {
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
        }
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            pEm->mMuteki_flag = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
            pEm->mJump_flag = 0;
            DAT_004b1f4c->m48 = 0;
            DAT_004b1f4c->m45 = 0;
            DAT_004b1f4c->m20 = 0;
        }
        break;
    }
    if (pEm->mMuteki_flag)
        pEm->m730 |= 3;
    else
        pEm->m730 &= ~3;
}

#endif

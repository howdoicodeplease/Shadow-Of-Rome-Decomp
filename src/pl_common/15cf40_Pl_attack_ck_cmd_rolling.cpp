// Recovered from pl_common.cpp: Pl_attack_ck_cmd_rolling at 0x15cf40, 892 bytes.
// Pl_attack_ck_cmd_rolling

#ifndef RECOVERED_PL_ATTACK_CK_CMD_ROLLING_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_ROLLING_CPP

#include "include/vu0.h"

class classMOTION_SPLINE;

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classCHARACTER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;     // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0x448 - 0xa0];
    unsigned long m448;            // +0x448
    unsigned char _pad_450[0x48e - 0x450];
    signed char m48e;              // +0x48e
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mOpt;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mb2;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char m4ca;              // +0x4ca
    unsigned char _pad_4cb[0x514 - 0x4cb];
    classCHARACTER *mpTarget;      // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWep_rh;         // +0x51c
    classWEAPON *mpWep_lh;         // +0x520
    unsigned char _pad_524[0x620 - 0x524];
    signed char m620;              // +0x620
    unsigned char _pad_621;
    short m622;                    // +0x622
    unsigned char _pad_624[0x7f4 - 0x624];
    unsigned int m7f4;             // +0x7f4
};

extern signed char start_frame[4] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern unsigned int DAT_004ea19c;

extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" float sqrtf(float);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void com_damage_hold_param_set(classPLAYER *, classCHARACTER *, int, int);
extern "C" void Pl_attack_param_set(classPLAYER *, int, int);

unsigned int Pl_attack_ck_cmd_rolling(classPLAYER * pPl)
{
    classCHARACTER * pChar;
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;

    pChar = pPl->mpTarget;
    pWep_rh = pPl->mpWep_rh;
    pWep_lh = pPl->mpWep_lh;
    if (!pChar) {
        return 0;
    }
    if (pChar->mCondition2 & 0x1400000000UL) {
        return 0;
    }
    if (pPl->m620 != 26) {
        return 0;
    }
    if (pPl->m4ca) {
        return 0;
    }
    if (pPl->m622) {
        return 0;
    }
    if (frame_no_get(pPl->mpMotion_spline, 0) < start_frame[DAT_004be304]) {
        if (pPl->m7f4 & 0x20000) {
            pPl->m622 = 1;
        }
        return 0;
    }
    if (frame_no_get(pPl->mpMotion_spline, 0) > 31) {
        return 0;
    }
    if (!(pChar->mCondition2 & 0xc) &&
        sqrtf((pChar->mPos[0] - pPl->mPos[0]) * (pChar->mPos[0] - pPl->mPos[0]) +
              (pChar->mPos[2] - pPl->mPos[2]) * (pChar->mPos[2] - pPl->mPos[2])) < 180.0f &&
        ABS(Dir_diff_get(pPl->mb2, Dir_get(pPl->mPos[0], pPl->mPos[2], pChar->mPos[0], pChar->mPos[2]))) < 1024 &&
        !pChar->m48e) {
        if (!(pChar->m448 & 0x80000000000UL) && pWep_rh && !(pPl->mCondition & 0x2000000000UL) &&
            (pWep_rh->mOpt & 0x1000000)) {
            if ((pPl->m7f4 & 0x20000) || (DAT_004ea19c & 0x1000000)) {
                if (pWep_rh->mOpt & 0x2000000000000UL) {
                    com_damage_hold_param_set(pPl, pChar, 1, 7);
                    return 1;
                }
                if (pWep_rh->mOpt & 0x8000000000000UL) {
                    Pl_attack_param_set(pPl, 11, 2065);
                    return 1;
                }
                if ((pWep_rh->mOpt & 3) == 1 && !(pWep_rh->mOpt & 0x420000000000000UL)) {
                    Pl_attack_param_set(pPl, 11, 2065);
                    return 1;
                }
            }
        }
        if (pWep_lh && (pWep_lh->mOpt & 3) == 2) {
            if ((pPl->m7f4 & 0x20000) || (DAT_004ea19c & 0x1000000)) {
                if (pWep_lh->mOpt & 0x20000000) {
                    Pl_attack_param_set(pPl, 11, 2082);
                    return 1;
                }
            }
        }
    }
    return 0;
}

#endif

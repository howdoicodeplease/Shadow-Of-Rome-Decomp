// Recovered from com_attack.cpp: Com_attack_silent_kill at 0x1db930, 1184 bytes.
// default returns 1; camera switch on (signed char)

// Recovered from com_attack.cpp: Com_attack_silent_kill at 0x1db930, 1184 bytes.
// Silent kill on a held victim.  State 0 picks the kill variant from the
// victim's kind (motions 0xaf4, 0xaf2, 0xaf3, 0xaf5) and stores it as the
// attack type.  State 1 plays the variant's sounds at the frames listed in
// the two .sdata tables (plus a blade sound at frame 30 for variant 2) and
// advances once the victim drops.  State 2 returns 1 when the motion ends.
// Each variant has its own 1-on-1 aux camera framing, and below state 2 the
// screen adjust follows the victim's height.

#ifndef RECOVERED_COM_ATTACK_SILENT_KILL_CPP
#define RECOVERED_COM_ATTACK_SILENT_KILL_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[144];
    float mPos[4] __attribute__((aligned(16))); // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[8];
    unsigned long m30; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[64];
    char *me0; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[552];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    unsigned char _pad_488[8];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[48];
    int mScr_adj_flag; // +0x4c4
    unsigned char _pad_4c8[88];
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[253];
    signed char mCom_attack_type; // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0; // +0x624
};

extern char DAT_00523230[];
extern unsigned short DAT_004b0b70[] __attribute__((section(".sdata")));
extern unsigned short DAT_004b0b68[] __attribute__((section(".sdata")));

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_silent_kill(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m484;

    switch (pCom->mCom_attack_rno0) {
    case 0: {
        int mot;
        pCom->mCondition |= 0x80000000UL;
        com_attack_param_init(pCom, 2, -1);
        com_wep_ex_motion_set(pCom, 1, 0);
        switch (pCom->m484->m448 & 7) {
        case 0:
            pCom->mCom_attack_type = 0;
            mot = 0xf4;
            break;
        case 1:
            pCom->mCom_attack_type = 1;
            mot = 0xf2;
            break;
        case 2:
            pCom->mCom_attack_type = 2;
            mot = 0xf3;
            break;
        case 3:
            pCom->mCom_attack_type = 3;
            mot = 0xf5;
            break;
        default:
            return 1;
        }
        pCom->mpMotion_spline->frame_add_set(mot | 0xa00, 64);
        pCom->mCom_attack_rno0++;
        break;
    }
    case 1:
        if (pCom->mCom_attack_type == 2 && frame_no_get(pCom->mpMotion_spline, 0) == 30)
            se_call(0x1b2f0600, (unsigned int)pCom, (float *)(pCom->me0 + 432), 0, 0, 0);
        if (DAT_004b0b70[pCom->mCom_attack_type] == frame_no_get(pCom->mpMotion_spline, 0))
            se_call(0x1b060600, (unsigned int)pCom, pCom->m520->mPos, 0, 0, 0);
        if (DAT_004b0b68[pCom->mCom_attack_type] + 2 == frame_no_get(pCom->mpMotion_spline, 0))
            se_call(0x0c000400, (unsigned int)pCom, pCom->m520->mPos, 0, 0, 0);
        if (!(pTgt->m30 & 0x80))
            pCom->mCom_attack_rno0++;
        break;
    case 2:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    if (pCom->mGroup == 0 || pTgt->mGroup == 0) {
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
        sceVu0CopyVector(pos0, pCom->mPos);
        sceVu0CopyVector(pos1, pTgt->mPos);
        switch ((signed char)pCom->mCom_attack_type) {
        case 0:
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.0f, 1.5f, -200, 1024, 53);
            break;
        case 1:
            pos0[1] += 38.0f;
            pos1[1] += 38.0f;
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.75f, 1.0f, -100, 1300, 53);
            break;
        case 2:
            pos0[1] += 50.0f;
            pos1[1] += 60.0f;
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.5f, 1.0f, -200, 3800, 53);
            break;
        case 3:
            pos0[1] += 50.0f;
            pos1[1] += 50.0f;
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.5f, 0.0f, 100, 1300, 53);
            break;
        }
    }
    if (pCom->mCom_attack_rno0 < 2) {
        float h;
        pCom->mHold_scr_adj_flag = pCom->mScr_adj_flag;
        h = pCom->mPos[1] - pTgt->mPos[1];
        if ((h < 0.0f ? -h : h) > 20.0f)
            pCom->mHold_scr_adj_flag |= 0x10000000;
        pCom->mCondition |= 16UL << 32;
    }
    pCom->mCondition |= 0x200000UL << 32;
    return 0;
}

#endif

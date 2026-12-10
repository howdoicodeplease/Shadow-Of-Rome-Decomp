// Recovered from com_attack.cpp: Com_attack_german_suplex at 0x1dbdd0, 1192 bytes.
// motion before meter in state 0

// Recovered from com_attack.cpp: Com_attack_german_suplex at 0x1dbdd0, 1192 bytes.
// German suplex struggle.  State 0 sets the struggle meter and its maximum
// from the victim's kind (or -100 when the victim's guard is broken) and
// plays the grab motion, then falls into state 1: for 240 frames each press
// drains the meter by 20% of the difficulty table entry, otherwise it refills
// up to the maximum; an empty meter throws (motion by kind) and advances,
// running out of time releases (motion 880, state 3).  State 2 waits for the
// victim to land, state 3 returns 1 when the motion ends.  The 1-on-1 aux
// camera frames both, and below state 3 the screen adjust follows the
// victim's height.

#ifndef RECOVERED_COM_ATTACK_GERMAN_SUPLEX_CPP
#define RECOVERED_COM_ATTACK_GERMAN_SUPLEX_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[29];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[80];
    short mTimer0; // +0x270
    short mTimer1; // +0x272
    unsigned char _pad_274[270];
    short m382; // +0x382
    unsigned char _pad_384[196];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    unsigned char _pad_488[8];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[48];
    int mScr_adj_flag; // +0x4c4
    unsigned char _pad_4c8[346];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int mCom_attack_ctrl_trg_c; // +0x630
};

extern char DAT_00523230[];
extern unsigned char DAT_004be304;
extern unsigned char DAT_004b1ab0[] __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_german_suplex(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m484;
    int mot;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        switch (pTgt->m448 & 7) {
        case 0:
            mot = 208;
            pCom->mTimer0 = 160;
            break;
        case 1:
            mot = 208;
            pCom->mTimer0 = 240;
            break;
        case 2:
            mot = 172;
            pCom->mTimer0 = 320;
            break;
        case 3:
            mot = 208;
            pCom->mTimer0 = 200;
            break;
        }
        if (pTgt->m382 < 0)
            pCom->mTimer0 = -100;
        com_wep_ex_motion_set(pCom, -1, 0);
        pCom->mpMotion_spline->frame_add_set(mot | 0x500, 64);
        pCom->mTimer1 = pCom->mTimer0;
        pCom->mCom_attack_timer = 240;
        pCom->mCom_attack_rno0++;
    case 1:
        if (--pCom->mCom_attack_timer != 0) {
            if (pCom->mCom_attack_ctrl_trg_c & 0x60000) {
                pCom->mTimer0 -= (short)(DAT_004b1ab0[DAT_004be304] * 20 / 100);
                pCom->mCondition2 |= 0x0080000000000000UL;
            } else {
                pCom->mTimer0++;
                if (pCom->mTimer0 > pCom->mTimer1)
                    pCom->mTimer0 = pCom->mTimer1;
            }
            if (pCom->mTimer0 < 0) {
                pCom->mCondition |= 0x81000000UL;
                switch (pTgt->m448 & 7) {
                case 0:
                case 1:
                case 3:
                    mot = 130;
                    break;
                case 2:
                    mot = 107;
                    break;
                }
                pCom->mpMotion_spline->frame_add_set(mot | 0x500, 64);
                pCom->mCom_attack_rno0++;
            }
            pCom->mCondition |= 0x200000;
            pCom->mCondition2 |= 0x0040000000000000UL;
        } else {
            pCom->mpMotion_spline->frame_add_set(880, 64);
            pCom->mCom_attack_rno0 += 2;
            se_call(0x0500050c, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            se_call_setid_com(0x2500090d, (unsigned int)pTgt, pTgt->mGroup, pTgt->mId, pTgt->mPos, 0, 0, 0);
        }
        break;
    case 2:
        if (pTgt->mCondition2 & 0x80) {
            pCom->mCondition |= 0x200000;
        } else {
            se_call(0x052f0600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    if (pCom->mGroup == 0 || pTgt->mGroup == 0) {
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
        sceVu0CopyVector(pos0, pCom->mPos);
        sceVu0CopyVector(pos1, pTgt->mPos);
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 1.0f, 3.5f, -100, 1550, 52);
    }
    if (pCom->mCom_attack_rno0 < 3) {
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

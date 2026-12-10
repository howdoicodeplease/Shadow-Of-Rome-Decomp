// Recovered from com_attack.cpp: Com_attack_rob_critical at 0x1dc4f0, 956 bytes.
// first shape

// Recovered from com_attack.cpp: Com_attack_rob_critical at 0x1dc4f0, 956 bytes.
// Critical weapon rob on a held opponent.  State 0 picks the weapon motion by
// the victim's damage type, plays motion 1348, makes the character invincible
// and turns it towards the victim.  State 1 keeps the screen adjust on the
// victim's height until frame 6, then knocks the victim down (vibration).
// State 2 ends invincibility after frame 62 (with a career point) and plays
// the sounds at frames 25, 12 and 14.  State 3 returns 1 when the motion
// ends.  The 1-on-1 aux camera frames both fighters throughout.

#ifndef RECOVERED_COM_ATTACK_ROB_CRITICAL_CPP
#define RECOVERED_COM_ATTACK_ROB_CRITICAL_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classSAVEDATA;
struct VIB_WORK;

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
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[612];
    classCHARACTER *m484; // +0x484
    unsigned char _pad_488[8];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[48];
    int mScr_adj_flag; // +0x4c4
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[342];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[63];
    signed char m664; // +0x664
    signed char m665; // +0x665
    unsigned char _pad_666[2];
    signed char m668; // +0x668
    unsigned char _pad_669[89];
    unsigned char m6c2; // +0x6c2
};

extern char DAT_00551c00[];
extern char DAT_00523230[];
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_rob_critical(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m484;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pTgt->m665) {
        case 0: com_wep_ex_motion_set(pCom, 4, 0); break;
        case 1: com_wep_ex_motion_set(pCom, 4, 2); break;
        case 2: com_wep_ex_motion_set(pCom, 4, 11); break;
        }
        pCom->mpMotion_spline->frame_add_set(1348, 64);
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        Dir_move(&pCom->mb2, Dir_get(pCom->mPos[0], pCom->mPos[2], pTgt->mPos[0], pTgt->mPos[2]), 2048);
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 5) {
            if (pTgt->m664 == 20) {
                pTgt->m668 = 3;
                set_common_vib(&DAT_004b1ba4, pCom->m6c2, 2, 7);
            }
            pCom->mCom_attack_rno0++;
        } else {
            float h;
            pCom->mHold_scr_adj_flag = pCom->mScr_adj_flag;
            h = pCom->mPos[1] - pTgt->mPos[1];
            if ((h < 0.0f ? -h : h) > 20.0f)
                pCom->mHold_scr_adj_flag |= 0x10000000;
            pCom->mCondition |= 16UL << 32;
        }
        break;
    case 2:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 62) {
            pCom->mMuteki_flag = 0;
            pCom->mJump_flag = 0;
            gain_career((classSAVEDATA *)DAT_00551c00, 18, 1);
            pCom->mCom_attack_rno0++;
        }
        if (frame_no_get(pCom->mpMotion_spline, 0) == 25)
            se_call(0x1300050a, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
        if (frame_no_get(pCom->mpMotion_spline, 0) == 12)
            se_call(0x1a2f0600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
        if (frame_no_get(pCom->mpMotion_spline, 0) == 14)
            se_call(0x0901090c, (unsigned int)pTgt, pTgt->mPos, 0, 0, 0);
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
        pos0[1] += 30.0f;
        pos1[1] += 30.0f;
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.75f, 0.9f, 50, 400, 61);
    }
    pCom->mCondition |= 0x0020000000800000UL;
    return 0;
}

#endif

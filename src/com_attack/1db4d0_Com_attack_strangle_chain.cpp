// Recovered from com_attack.cpp: Com_attack_strangle_chain at 0x1db4d0, 1108 bytes.
// int local for the hold count gives the short re-extension

// Recovered from com_attack.cpp: Com_attack_strangle_chain at 0x1db4d0, 1108 bytes.
// Chain strangle on a held victim.  State 0 sets the struggle count from the
// victim's kind (2, or 3 for kind 2), plays motion 98 and starts the timers.
// State 1 either finishes (timer 120: fracture and damage on a stunned
// victim, motion 868, sound) or releases (timer 0: motion 880, voice), and
// otherwise keeps the victim held at the grip offset and turns towards it.
// State 2 waits for the victim to drop, state 3 returns 1 when the motion
// ends.  The 1-on-1 aux camera frames both, and below state 3 the screen
// adjust follows the victim's height.

#ifndef RECOVERED_COM_ATTACK_STRANGLE_CHAIN_CPP
#define RECOVERED_COM_ATTACK_STRANGLE_CHAIN_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classEMNPC_CORE;
class classOBJ_MODEL;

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
    unsigned long m30; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[80];
    short mTimer0; // +0x270
    short mTimer1; // +0x272
    unsigned char _pad_274[268];
    short m380; // +0x380
    unsigned char _pad_382[198];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    short m488; // +0x488
    short m48a; // +0x48a
    unsigned char _pad_48c[4];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[44];
    int m4c0; // +0x4c0
    int mScr_adj_flag; // +0x4c4
    unsigned char _pad_4c8[346];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[63];
    signed char m664; // +0x664
    signed char m665; // +0x665
    unsigned char _pad_666[2];
    signed char m668; // +0x668
};

extern sceVu0FVECTOR DAT_00437af0[];
extern char DAT_00523230[];

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int fracture_set(classEMNPC_CORE *, int, int);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, short, int, unsigned char);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_strangle_chain(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m484;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pTgt->m448 & 7) {
        case 0:
        case 1:
        case 3:
            pCom->mCom_attack_timer = 2;
            break;
        case 2:
            pCom->mCom_attack_timer = 3;
            break;
        }
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_add_set(98, 64);
        pCom->mTimer0 = 60;
        pCom->mTimer1 = 240;
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pTgt->m664 != 25)
            pCom->mTimer0 = 120;
        if (pCom->mpMotion_spline->v1(0) != 0)
            pCom->mTimer0 = 120;
        if (pCom->mTimer0 == 120) {
            if (pTgt->m664 == 25) {
                fracture_set((classEMNPC_CORE *)pTgt, 4, 0);
                com_damage_life_set(pTgt, pTgt->m380 * 10);
                pTgt->m668 = 3;
            }
            pCom->mpMotion_spline->frame_add_set(868, 64);
            if (pCom->mGroup == 0)
                se_call(0x09050600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            pCom->mCondition |= 0x40000000;
            pCom->mCom_attack_rno0++;
        } else if (pCom->mTimer0 == 0) {
            if (pTgt->m664 == 25)
                pTgt->m668 = 4;
            pCom->mpMotion_spline->frame_add_set(880, 64);
            if (pCom->mGroup == 0)
                se_call_setid_com(0x0500050c, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            pCom->mCom_attack_rno0++;
        } else if (pTgt->m4c0 != 0) {
            int n = pTgt->m488;
            if (n != 0) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pTgt, DAT_00437af0[pTgt->m665], pTgt->m48a, n, 255, 1);
            Dir_move(&pCom->mb2, Dir_get(pCom->mPos[0], pCom->mPos[2], pTgt->mPos[0], pTgt->mPos[2]), 2048);
            }
        }
        break;
    case 2:
        if (!(pTgt->m30 & 0x80))
            pCom->mCom_attack_rno0++;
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
        pos0[1] += 50.0f;
        pos1[1] += 50.0f;
        set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 1.0f, 0.9f, -220, 500, 52);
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

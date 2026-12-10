// Recovered from com_damage.cpp: Com_damage_drag at 0x1c4ab0, 820 bytes.
// first shape

// Recovered from com_damage.cpp: Com_damage_drag at 0x1c4ab0, 820 bytes.
// Being dragged by a holder.  State 0 saves the position, makes the victim
// invincible and waits for the holder's grab motion (87) to start its own
// (2723), then follows the holder at the grip offset (.data 0x437bc0) until
// the holder starts dragging.  State 1 alternates the drag loop motions
// (2724/2725) with the holder's step flags, follows the holder's facing and
// position, and is released (state 2) when the holder stops dragging, is hit
// or has its hold broken.  State 2 plays the release (2726) and state 3
// returns 1 when it ends.

#ifndef RECOVERED_COM_DAMAGE_DRAG_CPP
#define RECOVERED_COM_DAMAGE_DRAG_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[612];
    classCHARACTER *m484; // +0x484
    unsigned char _pad_488[6];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[1];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[28];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    unsigned char _pad_4c0[8];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[410];
    signed char mCom_damage_rno0; // +0x668
    signed char mCom_damage_rno1; // +0x669
};

extern float DAT_00437bc0[];

extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);

int Com_damage_drag(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m484;
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        switch (pCom->mCom_damage_rno1) {
        case 0:
            sceVu0CopyVector(pCom->m4b0, pCom->mPos);
            pCom->mHold_disable_flag = 1;
            pCom->mMuteki_flag = -1;
            pCom->mJump_flag = 3;
            if (motion_no_get(pHold->mpMotion_spline, 0) == 87) {
                pCom->mpMotion_spline->frame_set(2723, 80);
                pCom->mCom_damage_rno1++;
            }
            break;
        case 1:
            if (pHold->mCondition & 0x80000) {
                pCom->mpMotion_spline->frame_set(2724, 80);
                pCom->mCom_damage_rno0 = 1;
                pCom->mCom_damage_rno1 = 0;
            }
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437bc0, 1, 1, 255, 1);
            break;
        }
        if (pHold->mCondition2 & 0x4fe)
            pCom->mCom_damage_rno0 = 2;
        break;
    case 1:
        switch (pCom->mCom_damage_rno1) {
        case 0:
            pCom->mpMotion_spline->frame_set(2724, 80);
            pCom->mCom_damage_rno1++;
        case 1:
            if (pHold->mCondition & 2)
                pCom->mCom_damage_rno1 = 2;
            break;
        case 2:
            pCom->mpMotion_spline->frame_set(2725, 80);
            pCom->mCom_damage_rno1++;
        case 3:
            if (pHold->mCondition & 1)
                pCom->mCom_damage_rno1 = 0;
            break;
        }
        if (!(pHold->mCondition & 0x80000) || (pHold->mCondition2 & 0x4fe) || (pHold->mHold_scr_adj_flag & 0x10000000))
            pCom->mCom_damage_rno0 = 2;
        pCom->mb2 = pHold->mb2;
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437bc0, 1, 1, 255, 1);
        break;
    case 2:
        pCom->mpMotion_spline->frame_set(2726, 64);
        pCom->mHold_disable_flag = 0;
        pCom->mMuteki_flag = 0;
        pCom->mJump_flag = 0;
        pCom->mCom_damage_rno0++;
    case 3:
        if (pCom->mpMotion_spline->v1(0) != 0)
            ret = 1;
        pCom->mCondition2 |= 1UL << 32;
        break;
    }
    if (pCom->mCom_damage_rno0 < 2)
        pCom->mCondition2 |= 0x80;
    pCom->mCondition2 |= 0x80000;
    return ret;
}

#endif

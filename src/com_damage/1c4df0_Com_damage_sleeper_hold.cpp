// Recovered from com_damage.cpp: Com_damage_sleeper_hold at 0x1c4df0, 1340 bytes.
// first shape

// Recovered from com_damage.cpp: Com_damage_sleeper_hold at 0x1c4df0, 1340 bytes.
// Victim side of the sleeper hold.  State 0 saves the position, sets up a
// 4-step hold and cries out; state 1 steps into the holder's grip (.data
// 0x437b70).  State 2 follows the holder until its choke motion (93) starts
// (state 3), state 3 follows the holder's frame until the holder decides:
// release (10, with a cough) or throw (20).  State 10 waits for the holder's
// drop motion (84) and state 11 returns 1 when it ends.  A hit on the holder
// at any point frees the victim (20), and state 21 turns it round and returns
// 1 when the escape motion ends.

#ifndef RECOVERED_COM_DAMAGE_SLEEPER_HOLD_CPP
#define RECOVERED_COM_DAMAGE_SLEEPER_HOLD_CPP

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
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[45];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[612];
    classCHARACTER *m484; // +0x484
    short mHold_count; // +0x488
    short mHold_count_max; // +0x48a
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[1];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[33];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    int m4c0; // +0x4c0
    int m4c4; // +0x4c4
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[339];
    signed char m621; // +0x621
    unsigned char _pad_622[70];
    signed char mCom_damage_rno0; // +0x668
};

extern float DAT_00437b70[];

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);

int Com_damage_sleeper_hold(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m484;
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mpMotion_spline->frame_set(1434, 64);
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        se_call_setid_com(0x0700090d, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        pCom->mHold_count++;
        pCom->mb2 = pHold->mb2;
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b70, pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0 = 2;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->v1(0) != 0)
            frame_add_set(pCom->mpMotion_spline, 0, 0);
        if (motion_no_get(pHold->mpMotion_spline, 0) == 93) {
            pCom->mpMotion_spline->frame_set((frame_no_get(pHold->mpMotion_spline, 0) << 16) | 0xaa7, 64);
            pCom->mCom_damage_rno0 = 3;
        }
        if (pHold->mCondition2 & 0x4fe) {
            pCom->mCom_damage_rno0 = 20;
        } else if (pHold->m4c0 != 0 || pHold->m4c4 != 0) {
            pCom->mb2 = pHold->mb2;
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b70, pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        }
        break;
    case 3:
        switch (pHold->m621) {
        case 1:
            pCom->mCom_damage_rno0 = 10;
            se_call_setid_com(0x0400090c, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            break;
        case 2:
            pCom->mCom_damage_rno0 = 20;
            break;
        default:
            frame_no_org_set(pCom->mpMotion_spline, frame_no_get(pHold->mpMotion_spline, 0) << 8, 0);
            break;
        }
        if (pHold->mCondition2 & 0x4fe) {
            pCom->mCom_damage_rno0 = 20;
        } else if (pHold->m4c0 != 0 || pHold->m4c4 != 0) {
            pCom->mb2 = pHold->mb2;
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b70, pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        }
        break;
    case 10:
        if (motion_no_get(pHold->mpMotion_spline, 0) == 84) {
            pCom->mpMotion_spline->frame_set((frame_no_get(pHold->mpMotion_spline, 0) << 16) | 0x39c, 64);
            pCom->mb2 = pHold->mb2;
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b70, pCom->mHold_count_max, pCom->mHold_count, 255, 1);
            pCom->mHold_damage_flag = 0;
            pCom->mCom_damage_rno0++;
        } else if (pHold->mCondition2 & 0x4fe) {
            pCom->mCom_damage_rno0 = 20;
        } else if (pHold->m4c0 != 0 || pHold->m4c4 != 0) {
            pCom->mb2 = pHold->mb2;
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b70, pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        }
        break;
    case 11:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mHold_disable_flag = 0;
            ret = 1;
            pCom->mMuteki_flag = 0;
            pCom->mJump_flag = 0;
        }
        break;
    case 20:
        pCom->mpMotion_spline->frame_set(926, 64);
        pCom->mCom_damage_rno0++;
    case 21:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mHold_damage_flag = 0;
            pCom->mHold_disable_flag = 0;
            pCom->mMuteki_flag = 0;
            pCom->mJump_flag = 0;
            null_dir_y_hosei(pCom->mpMotion_spline, (pCom->mb2 + 0x800) & 0xfff);
            move_sub_rotate_y(pCom->mpMotion_spline, 0x800, 0);
            pCom->mpMotion_spline->frame_set(2560, 64);
            ret = 1;
        }
        break;
    }
    if (pCom->mCom_damage_rno0 < 11)
        pCom->mCondition2 |= 0x80;
    return ret;
}

#endif

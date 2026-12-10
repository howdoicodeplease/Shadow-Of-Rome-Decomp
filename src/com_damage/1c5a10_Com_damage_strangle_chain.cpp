// Recovered from com_damage.cpp: Com_damage_strangle_chain at 0x1c5a10, 1356 bytes.
// locals declared mot, bank, ret for s2/s1/s0

// Recovered from com_damage.cpp: Com_damage_strangle_chain at 0x1c5a10, 1356 bytes.
// Victim side of the chain strangle.  State 0 saves the position, sets up a
// 4-step hold and picks the grip and motion by kind; state 1 steps into the
// grip (.data 0x437af0 by grip type).  State 2 bleeds at frame 80 and follows
// the strangler's frame while it holds on, then state 3 plays the collapse
// (motion by kind, .data 0x437b30 offsets) and cries out once on a killing
// blow.  States 4 and 5 release the victim (motion 0x370, or the kind's get-up
// when the strangle ends), and state 6 changes to the fall damage when the
// motion ends, or returns 1 for a dead victim.  Jump table: --rodata 0x49e730.

#ifndef RECOVERED_COM_DAMAGE_STRANGLE_CHAIN_CPP
#define RECOVERED_COM_DAMAGE_STRANGLE_CHAIN_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classWEAPON;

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
    unsigned char _pad_3[29];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[354];
    short mLife; // +0x382
    unsigned char _pad_384[34];
    short mSecall_check; // +0x3a6
    unsigned char _pad_3a8[160];
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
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
    unsigned char _pad_4ce[407];
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[2];
    signed char mCom_damage_rno0; // +0x668
};

extern sceVu0FVECTOR DAT_00437af0[];
extern sceVu0FVECTOR DAT_00437b30[];
extern float DAT_00437b80[];

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);

int Com_damage_strangle_chain(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m484;
    int mot;
    int bank;
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mCondition2 |= 1;
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        switch (pCom->m448 & 7) {
        case 0:
            com_wep_ex_motion_set(pCom, 4, 48);
            pCom->mCom_damage_type = 0;
            mot = 171;
            break;
        case 1:
        case 3:
            com_wep_ex_motion_set(pCom, 4, 8);
            pCom->mCom_damage_type = 1;
            mot = 99;
            break;
        case 2:
            com_wep_ex_motion_set(pCom, 4, 16);
            pCom->mCom_damage_type = 2;
            mot = 171;
            break;
        }
        pCom->mpMotion_spline->frame_set(mot | 0x500, 64);
        pCom->mCom_damage_rno0 = 1;
        break;
    case 1:
        pCom->mHold_count++;
        pCom->mb2 = pHold->mb2 & 0xfff;
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437af0[pCom->mCom_damage_type], pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0 = 2;
        }
        break;
    case 2:
        if (frame_no_get(pCom->mpMotion_spline, 0) == 80)
            Set_SOR_blood(pCom, 0, 0x501458, DAT_00437b80, 0xffff);
        if (pHold->mCondition & (0x200000UL << 32)) {
            frame_no_org_set(pCom->mpMotion_spline, frame_no_get(pHold->mpMotion_spline, 0) << 8, 0);
            if (pHold->m4c0 != 0 || pHold->m4c4 != 0) {
                pCom->mb2 = pHold->mb2 & 0xfff;
                hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437af0[pCom->mCom_damage_type], pCom->mHold_count_max, pCom->mHold_count, 255, 1);
            }
            break;
        }
    case 3:
        switch (pCom->m448 & 7) {
        case 0:
            mot = 172;
            break;
        case 1:
        case 3:
            mot = 146;
            break;
        case 2:
            mot = 172;
            break;
        }
        pCom->mpMotion_spline->frame_set(mot | 0x300, 64);
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437b30[pCom->mCom_damage_type], pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        pCom->mCom_damage_rno0 = 5;
        if (pCom->mLife < 0 && !(pCom->mSecall_check & 0x8000)) {
            se_call_setid_com(0x0100090f, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
            pCom->mSecall_check |= 0x8000;
        }
        break;
    case 4:
        pCom->mHold_damage_flag = 0;
        pCom->mHold_disable_flag = 0;
        pCom->mMuteki_flag = 0;
        pCom->mJump_flag = 0;
        pCom->mpMotion_spline->frame_set(0x10000370, 0x40040);
        pCom->mCom_damage_rno0 = 6;
        break;
    case 5:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mHold_damage_flag = 0;
            pCom->mHold_disable_flag = 0;
            pCom->mMuteki_flag = 0;
            pCom->mJump_flag = 0;
            switch (pCom->m448 & 7) {
            case 0:
            case 1:
            case 3:
                mot = 118;
                bank = 0;
                break;
            case 2:
                mot = 115;
                bank = 150;
                break;
            }
            pCom->mpMotion_spline->frame_set((mot | 0xa00) | (bank << 16), 0x40040);
            pCom->mCom_damage_rno0 = 6;
        }
        break;
    case 6:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            if (pCom->mLife >= 0) {
                switch (pCom->m448 & 7) {
                case 0:
                    com_damage_change(pCom, 44, 3, -1);
                    break;
                default:
                    com_damage_change(pCom, 2, 3, 54);
                    break;
                }
                pCom->mCom_damage_type = 1;
            } else {
                pCom->mCondition2 |= 8;
                ret = 1;
            }
        }
        break;
    }
    if (pCom->mCom_damage_rno0 < 6)
        pCom->mCondition2 |= 0x80;
    else
        pCom->mCondition |= 1;
    return ret;
}

#endif

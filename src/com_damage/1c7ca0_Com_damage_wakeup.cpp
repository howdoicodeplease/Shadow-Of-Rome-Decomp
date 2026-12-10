// Recovered from com_damage.cpp: Com_damage_wakeup at 0x1c7ca0, 1628 bytes.
// group 1: wake up from a hold

// Recovered from com_damage.cpp: Com_damage_wakeup at 0x1c7ca0, 1628 bytes.
// Getting up from a hold. State 0 picks the wake-up side from the grip
// kind, starts the motion and the 4-step hold; states 1-3 keep the
// victim in the holder's grip (position table at .data 0x4378f0) and
// release it when the holder lets go; state 4 waits for the motion and
// changes to the stun damage.

#ifndef RECOVERED_COM_DAMAGE_WAKEUP_CPP
#define RECOVERED_COM_DAMAGE_WAKEUP_CPP

#include "include/vu0.h"

#pragma inline_depth(8)

class classOBJ_MODEL;
class classADJ_SCR;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classSAVEDATA {
public:
    void gain_career(int no, int add);
};

class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[908];
    classCHARACTER *m38c; // +0x38c
    classCHARACTER *m390; // +0x390
    unsigned char _pad_394[340];
    unsigned long m4e8; // +0x4e8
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
    unsigned char _pad_220[36];
    float mSpd_y; // +0x244
    float mSpd_z; // +0x248
    unsigned char _pad_24c[356];
    unsigned char m3b0[152]; // +0x3b0
    unsigned long m448; // +0x448
    unsigned char _pad_450[52];
    classCHARACTER *m484; // +0x484
    short mHold_count; // +0x488
    short mHold_count_max; // +0x48a
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[1];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[1];
    int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[28];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    int m4c0; // +0x4c0
    int m4c4; // +0x4c4
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[78];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[324];
    signed char mCom_damage_no; // +0x664
    signed char mCom_damage_type; // +0x665
    short mCom_damage_timer; // +0x666
    signed char mCom_damage_rno0; // +0x668
    unsigned char _pad_669[7];
    signed char mStun_type; // +0x670
    void com_damage_init(int no, int type, int time, int flag, signed char stun);
    int com_damage_stun_time_get(int type);
};

extern sceVu0FVECTOR DAT_004378f0[];
extern classSAVEDATA DAT_00551c00;

extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void prepare(classADJ_SCR *);
extern "C" void no_adj(classADJ_SCR *);
extern "C" void old_offset_set(classADJ_SCR *, float *, int);
extern "C" int Dir_diff_get(short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void hold_pos_init(classCHARACTER *, classCHARACTER *, float *);
extern "C" void hold_pos_set(classCHARACTER *, classCHARACTER *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline void hold_release(classCHARACTER *pCom, classCHARACTER *pHold)
{
    sceVu0FMATRIX mat;

    pCom->mHold_damage_flag = 0;
    pCom->mHold_disable_flag = 0;
    pCom->mMuteki_flag = 0;
    pCom->mJump_flag = 0;
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 45.0f, 0.0f };
    if (pHold->mHold_scr_adj_flag & 0x10000000) {
        Vu0_make_matrix_Y(mat, pHold->mb2);
        sceVu0ApplyMatrix(pos, mat, pos);
        sceVu0AddVector(pCom->mPos, pHold->mPos, pos);
        prepare((classADJ_SCR *)pCom->m3b0);
        no_adj((classADJ_SCR *)pCom->m3b0);
        sceVu0SubVector(pos, pHold->mPos, pCom->mPos);
        old_offset_set((classADJ_SCR *)pCom->m3b0, pos, 0);
    }
}

inline int hold_release_check(classCHARACTER *pCom, classCHARACTER *pHold)
{
    if (pHold->mCondition & (0x10UL << 32)) {
        return 0;
    }
    hold_release(pCom, pHold);
    pCom->mCom_damage_rno0 = 4;
    return -1;
}

int Com_damage_wakeup(classCHARACTER *pCom)
{
    classCHARACTER *pHold_char;
    unsigned int ret_flag;

    pHold_char = pCom->m484;
    ret_flag = 0;
    switch (pCom->mCom_damage_rno0) {
    case 0:
        switch (pCom->m448 & 7) {
        case 0:
            pCom->mCom_damage_type ^= 1;
            pCom->mCom_damage_timer = 0;
            break;
        case 1:
            pCom->mCom_damage_timer = 4;
            break;
        case 2:
            pCom->mCom_damage_type ^= 1;
            pCom->mCom_damage_timer = 8;
            break;
        case 3:
            pCom->mCom_damage_type ^= 1;
            pCom->mCom_damage_timer = 12;
            break;
        }
        if (pCom->mCom_damage_type == 0) {
            pCom->mpMotion_spline->frame_set(1460, 64);
        } else {
            pCom->mpMotion_spline->frame_set(1473, 64);
        }
        if ((pCom->mCom_damage_type == 0 && ABS(Dir_diff_get(pCom->mb2, pHold_char->mb2)) < 1024) ||
            (pCom->mCom_damage_type == 1 && ABS(Dir_diff_get(pCom->mb2, pHold_char->mb2)) > 1024)) {
            if (pCom->mCom_damage_type) {
                pCom->mCom_damage_timer += 1;
            }
        } else if (pCom->mCom_damage_type == 0) {
            pCom->mCom_damage_timer += 3;
        } else {
            pCom->mCom_damage_timer += 2;
        }
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        if (hold_release_check(pCom, pHold_char) == 0) {
            if (frame_no_get(pCom->mpMotion_spline, 0) > 15) {
                if (!(pCom->mCom_damage_timer & 1)) {
                    pCom->mb2 = pHold_char->mb2 & 0xfff;
                } else {
                    pCom->mb2 = (pHold_char->mb2 + 0x800) & 0xfff;
                }
                hold_pos_init(pCom, pHold_char, DAT_004378f0[pCom->mCom_damage_timer]);
                pCom->mCom_damage_rno0++;
            }
        }
        break;
    case 2:
        pCom->mHold_count++;
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0++;
        }
    case 3:
        if (hold_release_check(pCom, pHold_char) == 0) {
            if (!(pCom->mCom_damage_timer & 1)) {
                pCom->mb2 = pHold_char->mb2 & 0xfff;
            } else {
                pCom->mb2 = (pHold_char->mb2 + 0x800) & 0xfff;
            }
            hold_pos_set(pCom, pHold_char);
        }
    case 4:
        if (pCom->mpMotion_spline->v1(0)) {
            if (pCom->mHold_damage_flag) {
                hold_release(pCom, pHold_char);
            }
            pCom->com_damage_init(11, 1, pCom->com_damage_stun_time_get(1), 0, pCom->mStun_type);
            if (pHold_char->mGroup == 0) {
                DAT_00551c00.gain_career(14, 1);
            }
        }
        break;
    }
    if (pCom->mCom_damage_no == 21 && pCom->mCom_damage_rno0 > 1 && pCom->mCom_damage_rno0 < 4) {
        pCom->mCondition2 |= 0x80;
    }
    return ret_flag;
}

#endif

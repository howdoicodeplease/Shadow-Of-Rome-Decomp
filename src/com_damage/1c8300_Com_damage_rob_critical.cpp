// Recovered from com_damage.cpp: Com_damage_rob_critical at 0x1c8300, 920 bytes.
// inverted grip-type if; late pos block; switch with default for kind

// Recovered from com_damage.cpp: Com_damage_rob_critical at 0x1c8300, 920 bytes.
// Victim side of the critical weapon rob.  State 0 saves the position, sets
// up the hold (4 steps) and hands the victim's weapon to the robber (damage
// type from the weapon's grip flags), or goes straight to the knock-back
// (state 3) when unarmed.  State 1 steps the victim into the robber's grip
// (.data 0x437890 by damage type), state 2 keeps it there until the robber
// lets go (returning 1).  State 3 knocks the victim back, places it in front
// of the robber when the robber's screen adjust is held, and changes to the
// fall damage by kind.

#ifndef RECOVERED_COM_DAMAGE_ROB_CRITICAL_CPP
#define RECOVERED_COM_DAMAGE_ROB_CRITICAL_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classADJ_SCR;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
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
    unsigned char _pad_520[325];
    signed char mCom_damage_type; // +0x665
    short mCom_damage_timer; // +0x666
    signed char mCom_damage_rno0; // +0x668
};

extern sceVu0FVECTOR DAT_00437890[];

extern "C" void status_set(classWEAPON *, int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void prepare(classADJ_SCR *);
extern "C" void no_adj(classADJ_SCR *);
extern "C" void old_offset_set(classADJ_SCR *, float *, int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);

int Com_damage_rob_critical(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m484;
    classWEAPON *pWep = pCom->mpWeapon;
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mCondition2 |= 1;
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 4;
        pCom->mJump_flag = 3;
        if (pWep != 0) {
            if ((pWep->m4e8 & 3) != 3)
                pCom->mCom_damage_type = 0;
            else if (!(pWep->m4e8 & (0x40000UL << 32)))
                pCom->mCom_damage_type = 1;
            else
                pCom->mCom_damage_type = 2;
            status_set(pWep, 7);
            pWep->m38c = pHold;
            pWep->m390 = pCom;
            pCom->mCom_damage_rno0 = 1;
        } else {
            pCom->mCom_damage_rno0 = 3;
        }
        pCom->mCom_damage_timer = 0;
        break;
    case 1:
        pCom->mHold_count++;
        pCom->mb2 = (pHold->mb2 + 0x800) & 0xfff;
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437890[pCom->mCom_damage_timer], pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0 = 2;
        }
        break;
    case 2:
        if (pHold->m4c0 != 0 || pHold->m4c4 != 0) {
            pCom->mb2 = (pHold->mb2 + 0x800) & 0xfff;
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437890[pCom->mCom_damage_timer], pCom->mHold_count_max, pCom->mHold_count, 255, 1);
        }
        if (!(pHold->mCondition & (0x200000UL << 32))) {
            pCom->mHold_damage_flag = 0;
            ret = 1;
            pCom->mHold_disable_flag = 0;
            pCom->mJump_flag = 0;
        }
        break;
    case 3:
        pCom->mpMotion_spline->frame_set(894, 64);
        if (pWep != 0) {
            pWep->m390 = 0;
            se_call_setid_com(0x0f00090c, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        }
        pCom->mHold_damage_flag = 0;
        pCom->mHold_disable_flag = 0;
        pCom->mMuteki_flag = 1;
        pCom->mJump_flag = 1;
        pCom->mSpd_y = 10.0f;
        pCom->mSpd_z = -15.0f;
        {
        sceVu0FMATRIX mat;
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
        switch (pCom->m448 & 7) {
        case 2:
            com_damage_change(pCom, 36, 2, -1);
            pCom->mCom_damage_type = 1;
            break;
        default:
            com_damage_change(pCom, 2, 2, 54);
            pCom->mCom_damage_type = 0;
            break;
        }
        break;
    }
    if (pCom->mCom_damage_rno0 < 3)
        pCom->mCondition2 |= 0x80;
    else
        pCom->mCondition2 |= 4;
    return ret;
}

#endif

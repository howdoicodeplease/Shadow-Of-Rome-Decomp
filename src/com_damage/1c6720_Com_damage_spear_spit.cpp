// Recovered from com_damage.cpp: Com_damage_spear_spit at 0x1c6720, 2348 bytes.
// Spear spit damage; local {0,0,45,0} initializer in .data, vib work referenced via the +0x280 sdata symbol.

// Recovered from com_damage.cpp: Com_damage_spear_spit at 0x1c6720, 2348 bytes.
// The character is run through by the holder's spear and lifted. State 0
// plays the stabbed motion with blood and sounds, state 1 counts the grip
// frames. While the holder keeps the spit pose (state 2) the character
// follows it facing away; otherwise state 20 drops it off the spear.
// States 10 to 12 are the throw off the spear: 11 follows the holder's
// frame until the throw ends and then lands or falls the character,
// 12 handles the finishing throw (fire and big damage). State 30 waits
// for the last motion and changes to the down damage.

#ifndef RECOVERED_COM_DAMAGE_SPEAR_SPIT_CPP
#define RECOVERED_COM_DAMAGE_SPEAR_SPIT_CPP

#include "include/vu0.h"

class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classEFFECT;
class classEMNPC_CORE;
class classOBJ_MODEL;
struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(unsigned int motion, unsigned int attr);
    unsigned char _pad_4[0x30];
    unsigned int m34; // +0x34
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x8d];
    float mPos[4] __attribute__((aligned(16))); // +0x90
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
    float m244; // +0x244
    float m248; // +0x248
    unsigned char _pad_24c[310];
    short mLife; // +0x382
    unsigned char _pad_384[44];
    unsigned char mAdj_scr[0x98]; // +0x3b0
    unsigned long m448; // +0x448
    unsigned char _pad_450[24];
    short m468; // +0x468
    unsigned char _pad_46a[26];
    classCHARACTER *mpHold; // +0x484
    short mHold_count; // +0x488
    short mHold_count_max; // +0x48a
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[1];
    signed char mHold_disable_flag; // +0x48e
    unsigned char _pad_48f[1];
    unsigned int mHold_scr_adj_flag; // +0x490
    unsigned char _pad_494[28];
    float m4b0[4] __attribute__((aligned(16))); // +0x4b0
    unsigned char _pad_4c0[8];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[78];
    classWEAPON *mpWeapon_rh; // +0x51c
    unsigned char _pad_520[324];
    signed char mCom_damage_id; // +0x664
    signed char mCom_damage_type; // +0x665
    short mCom_damage_timer; // +0x666
    signed char mCom_damage_rno0; // +0x668
    unsigned char _pad_669[2];
    signed char m66b; // +0x66b
    unsigned char _pad_66c[7];
    signed char mCom_damage_last_hold_type; // +0x673
    unsigned char _pad_674[78];
    unsigned char m6c2; // +0x6c2
};

extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hold_pos_move2(classCHARACTER *, classOBJ_MODEL *, int, int);
extern "C" void Vu0_make_matrix_Y(float (*)[4], short);
extern "C" void prepare(void *);
extern "C" void no_adj(void *);
extern "C" void old_offset_set(void *, float *, int);
extern "C" void live_status_change_A(classEMNPC_CORE *);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_org_set(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" int floor_check(void *, float *);
extern "C" void floor_hit_damage_set(classCHARACTER *, float);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);

int Com_damage_spear_spit(classCHARACTER *pCom)
{
    classCHARACTER *pHold_char;
    classWEAPON *pWep;
    float y0;
    unsigned int ret_flag;

    ret_flag = 0;
    pHold_char = pCom->mpHold;
    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mpMotion_spline->frame_add_set(1417, 64);
        sceVu0CopyVector(pCom->m4b0, pCom->mPos);
        pCom->mHold_disable_flag = 1;
        pCom->mHold_count = 0;
        pCom->mHold_count_max = 20;
        pCom->mMuteki_flag = -1;
        pCom->mJump_flag = 3;
        Set_SOR_blood(pCom, pHold_char->mpWeapon_rh, 0x200018, 0, 0xffff);
        se_call(0x02000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->mCom_damage_last_hold_type = 5;
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        pCom->mHold_count++;
        if (pCom->mHold_count >= pCom->mHold_count_max) {
            pCom->mHold_count = pCom->mHold_count_max;
            pCom->mCom_damage_rno0++;
        }
    case 2:
        if ((pHold_char->mCondition & (16UL << 32)) && !(pHold_char->mHold_scr_adj_flag & 0x10000000)) {
            pCom->mb2 = (pHold_char->mb2 + 2048) & 0xfff;
            hold_pos_move2(pCom, (classOBJ_MODEL *)pHold_char, pCom->mHold_count_max, pCom->mHold_count);
            break;
        }
        pCom->mpMotion_spline->frame_add_set(896, 0x40040);
    case 20:
        pCom->mHold_damage_flag = 0;
        pCom->mHold_disable_flag = 0;
        pCom->mMuteki_flag = 0;
        pCom->mJump_flag = 0;
        pCom->m244 = 0.0f;
        pCom->m248 = 0.0f;
        {
            sceVu0FMATRIX mat;
            sceVu0FVECTOR ofs = {0.0f, 0.0f, 45.0f, 0.0f};
            if (pHold_char->mHold_scr_adj_flag & 0x10000000) {
                Vu0_make_matrix_Y(mat, pHold_char->mb2);
                sceVu0ApplyMatrix(ofs, mat, ofs);
                sceVu0AddVector(pCom->mPos, pHold_char->mPos, ofs);
                prepare(pCom->mAdj_scr);
                no_adj(pCom->mAdj_scr);
                sceVu0SubVector(ofs, pHold_char->mPos, pCom->mPos);
                old_offset_set(pCom->mAdj_scr, ofs, 0);
            }
        }
        if (pCom->mGroup == 2 && pCom->mLife < 0) {
            live_status_change_A((classEMNPC_CORE *)pCom);
        }
        switch (pCom->m448 & 7) {
        case 0:
            com_damage_change(pCom, 44, 3, -1);
            break;
        default:
            com_damage_change(pCom, 2, 3, 54);
            break;
        }
        pCom->mCom_damage_type = 1;
        Call_dmg_se(pCom, 2319, 0);
        break;
    case 10:
        pCom->mCondition2 |= 0x800;
        if ((pCom->m448 & 7) == 2) {
            pCom->mCom_damage_rno0 += 2;
            break;
        }
        pCom->mpMotion_spline->frame_add_set(882, 64);
        pCom->mCom_damage_rno0++;
    case 11:
        pCom->mb2 = (pHold_char->mb2 + 2048) & 0xfff;
        if (!pCom->mpMotion_spline->v1(0) && (pHold_char->mCondition & (16UL << 32)) &&
            !(pHold_char->mHold_scr_adj_flag & 0x10000000)) {
            frame_no_org_set(pCom->mpMotion_spline, frame_no_get(pHold_char->mpMotion_spline, 0) << 8, 0);
            hold_pos_move2(pCom, (classOBJ_MODEL *)pHold_char, pCom->mHold_count_max, pCom->mHold_count);
        } else {
            pCom->mHold_damage_flag = 0;
            pCom->mHold_disable_flag = 0;
            pCom->mMuteki_flag = 0;
            pCom->mJump_flag = 1;
            if (pHold_char->mCondition & (16UL << 32)) {
                floor_check(pCom->mAdj_scr, &y0);
                if (pCom->mPos[1] - y0 < 20.0f) {
                    floor_hit_damage_set(pCom, -35.0f);
                    if (frame_no_get(pCom->mpMotion_spline, 0) > 51) {
                        if (pHold_char->mGroup == 0) {
                            set_common_vib(&DAT_004b1ba4, pHold_char->m6c2, 4, 7);
                        }
                        pCom->mJump_flag = 0;
                        com_damage_change(pCom, 2, 3, 54);
                        pCom->mCondition2 |= 8;
                    } else {
                        pCom->m244 = 5.0f;
                        pCom->m248 = -5.0f;
                        com_damage_change(pCom, 2, 2, 54);
                        pCom->mCondition2 |= 4;
                    }
                    pCom->mCom_damage_type = 0;
                    se_call(0x072f0600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                    Call_dmg_se(pCom, 0x0900090d, 0);
                } else {
                    pCom->mpMotion_spline->frame_add_set(0x0fff018e, 0x40040);
                    pCom->m244 = -35.0f;
                    pCom->m248 = 0.0f;
                    com_damage_change(pCom, 2, 2, 54);
                    pCom->mCom_damage_type = 0;
                    pCom->mCondition2 |= 4;
                }
                if (pCom->m448 & 7) {
                    if (frame_no_get(pCom->mpMotion_spline, 0) > 51) {
                        pCom->mpMotion_spline->frame_add_set(392, 64);
                    } else {
                        pCom->mpMotion_spline->frame_add_set(382, 64);
                    }
                } else {
                    pCom->mpMotion_spline->frame_add_set(391, 64);
                }
            } else if (frame_no_get(pCom->mpMotion_spline, 0) > 51) {
                pCom->mpMotion_spline->frame_add_set(399, 64);
                pCom->mb2 = Dir_get(pCom->mPos[0], pCom->mPos[2], pHold_char->mPos[0], pHold_char->mPos[2]);
                pCom->m244 = 5.0f;
                pCom->m248 = -5.0f;
                com_damage_change(pCom, 2, 2, 54);
                pCom->mCom_damage_type = 0;
                pCom->mCondition2 |= 4;
            } else {
                pCom->m468 = pHold_char->mb2;
                pCom->mJump_flag = 0;
                pCom->m244 = 0.0f;
                pCom->m248 = 0.0f;
                com_damage_change(pCom, 1, 0, 53);
                pCom->mCom_damage_type = 0;
                pCom->mCondition2 |= 2;
            }
        }
        if (pCom->mJump_flag) {
            pCom->mpMotion_spline->m34 |= 8;
        }
        break;
    case 12:
        if (frame_no_get(pCom->mpMotion_spline, 0) < 86 && (pHold_char->mCondition & (16UL << 32)) &&
            !(pHold_char->mHold_scr_adj_flag & 0x10000000)) {
            if (frame_no_get(pCom->mpMotion_spline, 0) == 83) {
                pWep = pHold_char->mpWeapon_rh;
                se_call_setid_com(0x190a0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            }
            hold_pos_move2(pCom, (classOBJ_MODEL *)pHold_char, pCom->mHold_count_max, pCom->mHold_count);
            break;
        }
        pCom->mHold_damage_flag = 0;
        pCom->mHold_disable_flag = 0;
        pCom->mJump_flag = 0;
        if ((pHold_char->mCondition & (16UL << 32)) && !(pHold_char->mHold_scr_adj_flag & 0x10000000)) {
            pCom->mCom_damage_last_hold_type = 5;
            com_damage_life_set(pCom, 300);
            pCom->mpMotion_spline->frame_add_set(924, 0x40040);
            Set_all_tbl_efc_obj(86, (classOBJ_MODEL *)pCom, 0, 8, 9, 16384);
            se_call(0x0d000400, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
            Call_dmg_se(pCom, 0x0900090d, 0);
            pCom->mCom_damage_rno0 = 30;
        } else {
            pCom->m244 = 0.0f;
            pCom->m248 = 0.0f;
            com_damage_change(pCom, 2, 3, 54);
            pCom->mCom_damage_type = 1;
            Call_dmg_se(pCom, 2319, 0);
        }
        break;
    case 30:
        if (pCom->mpMotion_spline->v1(0)) {
            com_damage_change(pCom, 36, 4, -1);
            pCom->m66b = 0;
            pCom->mCom_damage_type = 1;
            pCom->mCom_damage_timer = 120;
        }
        pCom->mCondition2 |= 4;
        break;
    }
    if (pCom->mCom_damage_id == 23 && pCom->mCom_damage_rno0 < 20) {
        pCom->mCondition2 |= 0x80;
    }
    return ret_flag;
}

#endif


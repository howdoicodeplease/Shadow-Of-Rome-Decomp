// Recovered from com_attack.cpp: Com_attack_spear_spit at 0x1e2fe0, 1056 bytes.
// ternary abs; bank/lo motion split

// Recovered from com_attack.cpp: Com_attack_spear_spit at 0x1e2fe0, 1056 bytes.
// Spear skewer on a held victim.  State 0 plays the skewer motion (variant by
// weapon flag bit 50) and applies the hit's damage to the victim.  State 1
// waits while the victim is skewered; with the long-spear flag a button press
// (or the demo flag) after frame 50 asks for the toss (motion 841, state 10),
// otherwise the release is state 20.  State 10 waits for the victim to drop,
// then states 11 and 20 return 1 when the motion ends, turning round first
// unless released (state 20).  In state 10 the 1-on-1 aux camera frames both,
// and below state 11 the screen adjust follows the victim's height.

#ifndef RECOVERED_COM_ATTACK_SPEAR_SPIT_CPP
#define RECOVERED_COM_ATTACK_SPEAR_SPIT_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;
class classHIT;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

struct HIT_WORK {
    unsigned char _pad_0[104];
    unsigned short m68; // +0x68
    unsigned char _pad_6a[6];
    unsigned long m70; // +0x70
};

class classWEAPON {
public:
    unsigned char _pad_0[1256];
    unsigned long m4e8; // +0x4e8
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
    unsigned char _pad_4c8[84];
    classWEAPON *mpWeapon; // +0x51c
    unsigned char _pad_520[257];
    signed char mCom_attack_type; // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int mCom_attack_ctrl_trg_c; // +0x630
    unsigned char _pad_634[4];
    classHIT *m638; // +0x638
    unsigned char _pad_63c[1];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned char _pad_63e[42];
    signed char m668; // +0x668
};

extern char DAT_00523230[];
extern unsigned int DAT_004ea19c;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void com_damage_life_set(classCHARACTER *, unsigned long, int);
extern "C" int notice_adj_damage_get(classEMNPC_CORE *, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" int set_1on1_aux_camera(classCAMERA_CTRL *, float *, float *, float, float, short, short, unsigned char);

int Com_attack_spear_spit(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->m484;
    classWEAPON *pWep = pCom->mpWeapon;

    switch (pCom->mCom_attack_rno0) {
    case 0: {
        int lo;
        int bank;
        HIT_WORK *pHit;
        pCom->mCondition |= 0x80000000UL;
        if (pWep->m4e8 & (0x40000UL << 32)) {
            lo = 52;
            bank = 35;
        } else {
            lo = 91;
            bank = 27;
        }
        pCom->mpMotion_spline->frame_add_set((lo | 0x300) | (bank << 16), 2128);
        pHit = get_hit_work_adr(pCom->m638, pCom->mCom_attack_work_no);
        if (pTgt->mGroup == 0)
            com_damage_life_set(pTgt, pHit->m70, pHit->m68);
        else
            com_damage_life_set(pTgt, pHit->m70, notice_adj_damage_get((classEMNPC_CORE *)pTgt, pHit->m68));
        pCom->mCom_attack_type = 0;
        pCom->mCom_attack_rno0++;
        break;
    }
    case 1:
        if (pTgt->m30 & 0x80) {
            if (pWep->m4e8 & (0x40000UL << 32)) {
                if (frame_no_get(pCom->mpMotion_spline, 0) > 50) {
                    if ((pCom->mCom_attack_ctrl_trg_c & 0x20000) || (DAT_004ea19c & 0x1000000))
                        pCom->mCom_attack_type = 1;
                }
                if (frame_no_get(pCom->mpMotion_spline, 0) > 54) {
                    if (pCom->mCom_attack_type == 0) {
                        pTgt->m668 = 20;
                        pCom->mCom_attack_rno0 = 20;
                    } else {
                        pCom->mpMotion_spline->frame_add_set(841, 64);
                        pTgt->m668 = 10;
                        pCom->mCom_attack_rno0 = 10;
                    }
                }
            } else if (frame_no_get(pCom->mpMotion_spline, 0) > 45) {
                pTgt->m668 = 20;
                pCom->mCom_attack_rno0 = 20;
            }
        } else {
            pCom->mCom_attack_rno0 = 20;
        }
        break;
    case 10:
        if (!(pTgt->m30 & 0x80))
            pCom->mCom_attack_rno0 = 11;
        break;
    case 11:
    case 20:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            if (pCom->mCom_attack_rno0 != 20) {
                null_dir_y_hosei(pCom->mpMotion_spline, (pCom->mb2 + 0x800) & 0xfff);
                move_sub_rotate_y(pCom->mpMotion_spline, 0x800, 0);
            }
            pCom->mpMotion_spline->frame_add_set(2560, 8256);
            return 1;
        }
        break;
    }
    if (pCom->mCom_attack_rno0 == 10) {
        if (pCom->mGroup == 0 || pTgt->mGroup == 0) {
            sceVu0FVECTOR pos0;
            sceVu0FVECTOR pos1;
            sceVu0CopyVector(pos0, pCom->mPos);
            sceVu0CopyVector(pos1, pTgt->mPos);
            pos0[1] += 40.0f;
            pos1[1] += 40.0f;
            set_1on1_aux_camera((classCAMERA_CTRL *)DAT_00523230, pos0, pos1, 0.75f, 1.0f, 150, 3200, 60);
        }
    }
    if (pCom->mCom_attack_rno0 < 11 && pTgt->mCom_attack_rno0 < 20) {
        float h;
        pCom->mHold_scr_adj_flag = pCom->mScr_adj_flag;
        h = pCom->mPos[1] - pTgt->mPos[1];
        if ((h < 0.0f ? -h : h) > 20.0f)
            pCom->mHold_scr_adj_flag |= 0x10000000;
        pCom->mCondition |= 16UL << 32;
    }
    pCom->mCondition |= 0x0020000040000000UL;
    return 0;
}

#endif

// Recovered from com_attack.cpp: Com_attack_use_food at 0x1dd610, 1472 bytes.
// jump table via --rodata; >= 30; mat declared before pos

// Recovered from com_attack.cpp: Com_attack_use_food at 0x1dd610, 1472 bytes.
// Eating food.  State 0 plays the eat start (2779) and sets the bite size
// from the food kind (37/38/39), scaled by the difficulty table for a player;
// state 1 starts the chew loop.  From frame 30 of a bite (state 2) the food's
// effect or sound plays at the mouth and the bite (scaled by the mode's table)
// heals the character: if it uses up the food, the food is spent (kind 37
// gives a career point and the finish motion, state 4), otherwise the food
// shrinks and the loop goes on (state 3) until the character is at full
// life.  State 3 chews (faster on button presses) and repeats the bite,
// state 4 drops the leftover after frame 61, state 5 returns 1 when the
// motion ends.  The jump table is pinned with --rodata 0x49e800 and the mouth offset with
// --data 0x4381c0.

#ifndef RECOVERED_COM_ATTACK_USE_FOOD_CPP
#define RECOVERED_COM_ATTACK_USE_FOOD_CPP

#include "include/vu0.h"

class classSAVEDATA;
class classEFFECT;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[895];
    short mLife; // +0x382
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
    unsigned char _pad_b4[44];
    char *me0; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[80];
    short mTimer0; // +0x270
    unsigned char _pad_272[270];
    short mLife_max; // +0x380
    short mLife; // +0x382
    unsigned char _pad_384[412];
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[254];
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[11];
    unsigned int mCom_attack_ctrl_trg_c; // +0x630
};

extern char DAT_00551c00[];
extern unsigned char DAT_004be304;
extern unsigned char DAT_00551401;
extern unsigned short DAT_004b1a98[] __attribute__((section(".sdata")));
extern unsigned short DAT_004b1aa0[] __attribute__((section(".sdata")));
extern unsigned short DAT_004b1aa8[] __attribute__((section(".sdata")));

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void com_damage_life_set(classCHARACTER *, unsigned long, int);
extern "C" int life_set(classWEAPON *, int, int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);

int Com_attack_use_food(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->m520;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        com_wep_ex_motion_set(pCom, 0, 0);
        pCom->mpMotion_spline->frame_set(2779, 64);
        switch (pWep->mId) {
        case 37: pCom->mTimer0 = 128; break;
        case 38: pCom->mTimer0 = 96; break;
        case 39: pCom->mTimer0 = 64; break;
        }
        if (pCom->mGroup == 0)
            pCom->mTimer0 = pCom->mTimer0 * DAT_004b1a98[DAT_004be304] / 100;
        pCom->mCom_attack_timer = 0;
        pCom->mCom_attack_rno0 = 1;
    case 1:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mpMotion_spline->frame_set(0x100000db, 64);
            pCom->mCom_attack_rno0 = 2;
        }
        break;
    case 2:
        if (pWep == 0) {
            pCom->mpMotion_spline->frame_set(0x0fff05db, 0x400c0);
            pCom->mCom_attack_rno0 = 5;
            break;
        }
        if (frame_no_get(pCom->mpMotion_spline, 0) >= 30) {
            sceVu0FMATRIX mat;
            sceVu0FVECTOR pos = { 0.0f, -8.0f, 10.0f, 1.0f };
            unsigned int cost;
            Vu0_make_matrix_Y(mat, pCom->mb2);
            sceVu0ApplyMatrix(pos, mat, pos);
            sceVu0AddVector(pos, (float *)(pCom->me0 + 688), pos);
            switch (pWep->mId) {
            case 37:
                Set_all_tbl_efc_pos(20, 512, pos);
            case 38:
            case 39:
                if (pCom->mGroup == 0)
                    se_call(0x18250600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                else
                    se_call(0x36250600, (unsigned int)pCom, pCom->mPos, 0, 0, 0);
                break;
            }
            if (DAT_00551401 == 1)
                cost = pCom->mTimer0 * DAT_004b1aa8[DAT_004be304] / 100;
            else
                cost = pCom->mTimer0 * DAT_004b1aa0[DAT_004be304] / 100;
            if (pWep->mLife <= cost) {
                com_damage_life_set(pCom, 0, -pWep->mLife);
                if (pWep->mId == 37) {
                    life_set(pWep, 1, 1);
                    pCom->mpMotion_spline->frame_set(0x200000db, 64);
                    if (pCom->mGroup == 0)
                        gain_career((classSAVEDATA *)DAT_00551c00, 38, 1);
                    pCom->mCondition |= 0x8000UL << 32;
                    pCom->mCom_attack_rno0 = 4;
                } else {
                    life_set(pWep, 1, 0);
                    pCom->mpMotion_spline->frame_set(0x0fff05db, 0x400c0);
                    pCom->mCom_attack_rno0 = 5;
                }
                break;
            }
            com_damage_life_set(pCom, 0, -pCom->mTimer0);
            life_set(pWep, 0, -cost);
            if (pCom->mLife == pCom->mLife_max) {
                pCom->mpMotion_spline->frame_set(0x0fff05db, 0x400c0);
                pCom->mCom_attack_rno0 = 5;
                break;
            }
            pCom->mCom_attack_rno0 = 3;
        }
    case 3:
        if (pCom->mGroup == 0 && (pCom->mCom_attack_ctrl_trg_c & 0x40000))
            pCom->mCom_attack_timer = 6;
        if (pCom->mCom_attack_timer != 0) {
            pCom->mCom_attack_timer--;
            frame_add_set(pCom->mpMotion_spline, 512, 0);
        } else {
            frame_add_set(pCom->mpMotion_spline, 256, 0);
        }
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mpMotion_spline->frame_set(0x100000db, 64);
            pCom->mCom_attack_rno0 = 2;
        }
        break;
    case 4:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 61) {
            if (pWep != 0)
                throw_param_set(pWep, 4, (classOBJ_MODEL *)pWep);
            pCom->mCom_attack_rno0++;
        }
        break;
    case 5:
        if (pCom->mpMotion_spline->v1(0) != 0)
            return 1;
        break;
    }
    pCom->mCondition &= 0xffffffffbfffffffULL;
    pCom->mCondition |= 0x40001;
    return 0;
}

#endif

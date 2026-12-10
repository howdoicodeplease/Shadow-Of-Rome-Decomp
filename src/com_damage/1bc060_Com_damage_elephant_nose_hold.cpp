// Recovered from com_damage.cpp: Com_damage_elephant_nose_hold at 0x1bc060, 1252 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_elephant_nose_hold at 0x1bc060, 1252 bytes.
// Held by the elephant's trunk: follows the trunk position while the
// elephant squeezes, takes damage on its sequence flag and is thrown or
// dropped by damage type.

#ifndef RECOVERED_COM_DAMAGE_ELEPHANT_NOSE_HOLD_CPP
#define RECOVERED_COM_DAMAGE_ELEPHANT_NOSE_HOLD_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[45];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[44];
    char *mpWmat; // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[680];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[182];
    classCHARACTER *m584; // +0x584
    unsigned char _pad_588[221];
    signed char mCom_damage_type; // +0x665
    unsigned char _pad_666[2];
    signed char mCom_damage_rno0; // +0x668
};

extern float DAT_00437c90[2][4];

extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Vu0_make_matrix_Y(float (*)[4], short);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

int Com_damage_elephant_nose_hold(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m584;
    int ret = 0;
    float pos[4];
    float ofs[4];
    float mat[4][4];

    switch (pCom->mCom_damage_rno0) {
    case 0: {
        pCom->mCom_damage_rno0++;
        pCom->mMuteki_flag = -1;
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 4096);
        int frame = frame_no_get(pHold->mpMotion_spline, 0);
        com_wep_ex_motion_set(pCom, 4, 15);
        pCom->mpMotion_spline->set((frame << 16) | 252, 0x40040);
    }
    case 1:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 4096);
        pCom->mJump_flag = 1;
        sceVu0SubVector(pos, (float *)(pHold->mpWmat + 2096), pHold->mPos);
        Vu0_make_matrix_Y(mat, pHold->mb2);
        sceVu0ApplyMatrix(ofs, mat, DAT_00437c90[1]);
        sceVu0AddVector(pos, pos, ofs);
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, pos, 1, 1, 7, 0);
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
        }
        if (pCom->mCom_damage_type == 1) {
            pCom->mCom_damage_rno0++;
            com_wep_ex_motion_set(pCom, 4, 15);
            pCom->mpMotion_spline->set(253, 64);
        }
        break;
    case 2:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 4096);
        pCom->mJump_flag = 1;
        sceVu0SubVector(pos, (float *)(pHold->mpWmat + 2096), pHold->mPos);
        Vu0_make_matrix_Y(mat, pHold->mb2);
        sceVu0ApplyMatrix(ofs, mat, DAT_00437c90[1]);
        sceVu0AddVector(pos, pos, ofs);
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, pos, 1, 1, 7, 0);
        if (seq_get(pHold->mpMotion_spline, 0) & 0x40000) {
            pCom->mMuteki_flag = 0;
            com_damage_life_set(pCom, 100);
            pCom->mMuteki_flag = -1;
            se_call_setid_com(0x0900050c, (unsigned int)pCom, pCom->m1, pCom->m2, pCom->mPos, 0, 0, 0);
        }
        if (pCom->mCom_damage_type == 2) {
            pCom->mCom_damage_rno0 = 3;
            com_wep_ex_motion_set(pCom, 4, 15);
            pCom->mpMotion_spline->set(254, 0x40040);
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c90[0], 1, 1, 255, 1);
        }
        if (pCom->mCom_damage_type == 3) {
            pCom->mCom_damage_rno0 = 4;
            com_wep_ex_motion_set(pCom, 4, 15);
            pCom->mpMotion_spline->set(255, 0x40040);
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c90[0], 1, 1, 255, 1);
        }
        break;
    case 3:
        if (frame_no_get(pCom->mpMotion_spline, 0) == 90) {
            se_call_setid_com(0x1300050a, (unsigned int)pCom, pCom->m1, pCom->m2, pCom->mPos, 0, 0, 0);
        }
        pCom->mJump_flag = 1;
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mMuteki_flag = 10;
            ret = 1;
        }
        break;
    case 4: {
        pCom->mJump_flag = 1;
        int frame = frame_no_get(pCom->mpMotion_spline, 0);
        if (seq_get(pHold->mpMotion_spline, 0) & 0x40000) {
            pCom->mMuteki_flag = 0;
            com_damage_life_set(pCom, 2000);
            pCom->mMuteki_flag = -1;
        }
        if (frame >= 244 || pCom->mpMotion_spline->end_check(0)) {
            pCom->mCom_damage_rno0 = 5;
            pCom->mpMotion_spline->set(2771, 0x40040);
        }
        break;
    }
    case 5:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mMuteki_flag = 10;
            ret = 1;
        }
        break;
    }
    pCom->mCondition2 |= 0x80;
    return ret;
}

#endif

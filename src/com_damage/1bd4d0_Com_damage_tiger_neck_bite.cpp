// Recovered from com_damage.cpp: Com_damage_tiger_neck_bite at 0x1bd4d0, 1472 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: Com_damage_tiger_neck_bite at 0x1bd4d0, 1472 bytes.
// Bitten in the neck by the tiger: follows the tiger at fixed hold
// offsets, shakes free with pad input (rno 20) or is killed (rno 30).

#ifndef RECOVERED_COM_DAMAGE_TIGER_NECK_BITE_CPP
#define RECOVERED_COM_DAMAGE_TIGER_NECK_BITE_CPP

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
    unsigned char _pad_220[80];
    short m270; // +0x270
    unsigned char _pad_272[272];
    short m382; // +0x382
    unsigned char _pad_384[324];
    signed char mJump_flag; // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[182];
    classCHARACTER *m584; // +0x584
    unsigned char _pad_588[221];
    signed char mCom_damage_type; // +0x665
    short mCom_damage_timer; // +0x666
    signed char mCom_damage_rno0; // +0x668
};

extern float DAT_00437c20[4];
extern float DAT_00437c30[4];
extern float DAT_00437c40[4];
extern float DAT_00437c50[4];

class classWEAPON;

extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void hold_pos_move(classCHARACTER *, classOBJ_MODEL *, float *, int, int, int, unsigned char);
extern "C" int hold_pos_dist_check(classCHARACTER *, classOBJ_MODEL *, float *, float);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classWEAPON *, unsigned int, float *, unsigned short);
extern "C" int Pl_pad_input_check(classCHARACTER *);
extern "C" void se_call(unsigned int, classCHARACTER *, float *, unsigned int, signed char, unsigned char);

int Com_damage_tiger_neck_bite(classCHARACTER *pCom)
{
    classCHARACTER *pHold = pCom->m584;
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        frame_add_set(pCom->mpMotion_spline, 0, 0);
        pCom->m270 = 600;
        pCom->mCom_damage_rno0++;
        break;
    case 1:
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c20, 1, 1, 255, 1);
        com_wep_ex_motion_set(pCom, 4, 13);
        pCom->mpMotion_spline->set(2812, 64);
        pCom->mCom_damage_rno0++;
    case 2:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 256);
        if (!hold_pos_dist_check(pCom, (classOBJ_MODEL *)pHold, DAT_00437c20, 80.0f)) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c20, 1, 1, 255, 1);
        }
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mCom_damage_rno0++;
        }
        break;
    case 3:
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c30, 1, 1, 255, 1);
        com_wep_ex_motion_set(pCom, 4, 13);
        pCom->mpMotion_spline->set(2808, 64);
        Set_SOR_blood(pCom, 0, 24, (float *)(pCom->mpWmat + 624), 0xffff);
        pCom->mCom_damage_rno0++;
    case 4:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 256);
        if (!hold_pos_dist_check(pCom, (classOBJ_MODEL *)pHold, DAT_00437c30, 5.0f)) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c30, 1, 1, 255, 1);
        }
        if (pCom->mpMotion_spline->end_check(0)) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c30, 1, 1, 255, 1);
            Set_SOR_blood(pCom, 0, 0x300019, (float *)(pCom->mpWmat + 624), 0xffff);
        }
        if (pCom->m382 >= 0) {
            pCom->mCom_damage_timer -= (short)(Pl_pad_input_check(pCom) * 10);
            if (pCom->mCom_damage_timer <= 0) {
                frame_add_set(pCom->mpMotion_spline, 0, 0);
                pCom->mCom_damage_type = 16;
                pCom->mCom_damage_rno0 = 20;
                break;
            }
        }
        if (pCom->m382 < 0 || --pCom->m270 < 0) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->mCom_damage_type = 17;
            pCom->mCom_damage_rno0 = 30;
        }
        break;
    case 20:
        hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c40, 1, 1, 255, 1);
        com_wep_ex_motion_set(pCom, 4, 13);
        pCom->mpMotion_spline->set(1023, 64);
        pCom->mCom_damage_rno0++;
        break;
    case 21:
        if (frame_no_get(pCom->mpMotion_spline, 0) == 24) {
            se_call(0x182f0600, pHold, pHold->mPos, 0, 0, 0);
        }
        if (frame_no_get(pCom->mpMotion_spline, 0) == 66) {
            se_call(0x1a2f0600, pHold, pHold->mPos, 0, 0, 0);
        }
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 256);
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            ret = 1;
        }
        break;
    case 30:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 256);
        if (pCom->mCom_damage_type == 32) {
            hold_pos_move(pCom, (classOBJ_MODEL *)pHold, DAT_00437c50, 1, 1, 255, 1);
            com_wep_ex_motion_set(pCom, 4, 13);
            pCom->mpMotion_spline->set(1021, 64);
            pCom->mCom_damage_rno0++;
        }
        break;
    case 31:
        Dir_move(&pCom->mb2, pHold->mb2 + 2048, 256);
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            if (pCom->m382 < 0) {
                pCom->mCondition2 |= 0x400000008UL;
            }
            ret = 1;
        }
        break;
    }
    pCom->mCondition2 |= 0x80;
    return ret;
}

#endif

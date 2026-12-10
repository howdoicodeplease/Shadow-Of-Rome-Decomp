// Recovered from com_damage.cpp: Com_damage_large_gladiator_hip_burn at 0x1c2d20, 572 bytes.
// first shape

// Recovered from com_damage.cpp: Com_damage_large_gladiator_hip_burn at
// 0x1c2d20, 572 bytes.
// Large gladiator with a burning backside: state 0 makes him invincible,
// plays motion 2728 and lights the fire effect at the .data offset
// (build with --data 0x437bd0), then falls into state 1, which keeps the burn
// sound looping while the camera is within 1500 units (killing it when
// further away) and from frame 176 swaps to the smoke effect and stops the
// sound.  State 2 ends invincibility and returns 1 when the motion ends.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_HIP_BURN_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_HIP_BURN_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

class classCHARACTER {
public:
    unsigned char mBe_flag; // +0x0
    unsigned char _pad_1[47];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[390];
    short mSecall_check; // +0x3a6
    unsigned char _pad_3a8[293];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[410];
    signed char mCom_damage_rno0; // +0x668
};

extern float (*DAT_00507e20)[4];

extern "C" classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);
extern "C" float Fpu_distance(float *, float *);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

int Com_damage_large_gladiator_hip_burn(classCHARACTER *pCom)
{
    sceVu0FVECTOR ofs = { 0.0f, -30.0f, -30.0f, 1.0f };
    int ret = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mCondition2 |= 1;
        pCom->mBe_flag &= 0xef;
        pCom->mMuteki_flag = -1;
        pCom->mpMotion_spline->frame_set(2728, 64);
        Set_all_tbl_efc_obj(61, (classOBJ_MODEL *)pCom, ofs, 7, 9, 1024);
        pCom->mCom_damage_rno0++;
    case 1: {
        sceVu0FVECTOR pos;
        sceVu0CopyVector(pos, *DAT_00507e20);
        pos[3] = 1.0f;
        if (Fpu_distance(pCom->mPos, pos) > 1500.0f) {
            Se_kill(0x04c00600, (unsigned int)pCom);
            pCom->mSecall_check &= 0xff00;
        } else {
            if ((pCom->mSecall_check & 0xff) != 0) {
                se_call(0x04c00600, (unsigned int)pCom, pos, 4, 0, 0);
            } else {
                se_call(0x04c00600, (unsigned int)pCom, pos, 0, 0, 0);
                pCom->mSecall_check |= 0x50;
            }
            pCom->mSecall_check--;
        }
        if (frame_no_get(pCom->mpMotion_spline, 0) > 175) {
            Set_all_tbl_efc_obj(62, (classOBJ_MODEL *)pCom, ofs, 7, 9, 1024);
            pCom->mCom_damage_rno0++;
            Se_kill(0x04c00600, (unsigned int)pCom);
            pCom->mSecall_check &= 0xff00;
        }
    }
    case 2:
        if (pCom->mpMotion_spline->v1(0) != 0) {
            pCom->mMuteki_flag = 0;
            ret = 1;
        }
        break;
    }
    pCom->mCondition2 |= 2;
    return ret;
}

#endif

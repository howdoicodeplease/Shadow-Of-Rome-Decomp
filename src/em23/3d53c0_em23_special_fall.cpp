// Recovered from em23.cpp: em23_special_fall at 0x3d53c0, 480 bytes.
// em23_special_fall

#ifndef RECOVERED_EM23_SPECIAL_FALL_CPP
#define RECOVERED_EM23_SPECIAL_FALL_CPP

// Recovered from em23.cpp: em23_special_fall at 0x3d53c0, 480 bytes.
// Enemy 23's special fall. The first frame flags the fall in the shared
// enemy state, sets the jump flag, starts the fall motion and lets the
// character drop from rest under a pull of 0.5 a frame. While falling it
// moves down, and once it reaches the floor it stands on it, stops, and
// starts the landing motion. When the landing motion ends it clears the
// shared flag.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCHARACTER;
class classMOTION_SPLINE;
class classPLAYER;
class classWORK_MAN;

// The vtable pointer is at +0, ahead of the derived class's data.
class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual int end_check(int);    // vtable +0x0c
    virtual void set(int, int);    // vtable +0x10
};

class classMOTION : public classMOTION_BASE {
public:
    unsigned char _pad_4[0x34 - 4];
    unsigned int mFlag;            // +0x34
};

struct EM23_SHARE {
    unsigned char _pad_0[8];
    unsigned char mFall_flag;      // +0x08
    unsigned char _pad_9[0x24 - 9];
    unsigned char m24;             // +0x24
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    sceVu0FVECTOR mOld_pos;        // +0xa0
    unsigned char _pad_b0[0x21c - 0xb0];
    classMOTION * mpMotion;        // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    sceVu0FVECTOR mSpd;            // +0x240
    sceVu0FVECTOR mRate;           // +0x250
    unsigned char _pad_260[0x4c8 - 0x260];
    signed char mJump_flag;        // +0x4c8
    unsigned char _pad_4c9[0x73b - 0x4c9];
    unsigned char mEmnpc_rno3;     // +0x73b
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern int DAT_004e69e0;
extern int DAT_004c8a60;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, void *, void *);

void em23_special_fall(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;
    sceVu0FVECTOR oldvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1fe4->mFall_flag = 1;
        pEm->mJump_flag = 2;
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 176);
        pEm->mpMotion->set(0x210ae2, 64);
        frame_add_set((classMOTION_SPLINE *)pEm->mpMotion, DAT_004b1fe4->m24 ? 0 : 0, 0);
        pEm->mSpd[1] = 0.0f;
        pEm->mRate[1] = -0.5f;
        break;
    case 1:
        pEm->mPos[1] += pEm->mSpd[1];
        pEm->mSpd[1] += pEm->mRate[1];
        sceVu0CopyVector(oldvec, pEm->mPos);
        oldvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag && Adj_scr_floor_height_check_main((classADJ_SCR_MAN *)&DAT_004c8a60, oldvec, pEm->mPos, is_pos, is_norm)) {
            pEm->mEmnpc_rno3++;
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
            pEm->mpMotion->mFlag &= ~8;
            pEm->mSpd[0] = pEm->mSpd[1] = pEm->mSpd[2] = 0.0f;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 176);
            pEm->mpMotion->set(0x220ae2, 64);
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1fe4->mFall_flag = 0;
        }
        break;
    }
}

#endif

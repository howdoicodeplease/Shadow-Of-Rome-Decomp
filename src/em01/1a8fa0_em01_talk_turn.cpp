// Recovered from em01.cpp: em01_talk_turn at 0x1a8fa0, 528 bytes.
// group2: switch with case 2 falling into 3; Dir_get/Dir_move return int

// em01_talk_turn at 0x1a8fa0, 528 bytes.

#ifndef RECOVERED_EM01_TALK_TURN_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x710 - 0x220];
    unsigned int mCtrl_attr;        // +0x710
};

extern classPLAYER *DAT_004e6e60;

unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
int Dir_get(float, float, float, float);
int Dir_move(short *, short, short);
void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

void em01_talk_turn(classEMNPC_EX *pEm)
{
    classPLAYER *pPl;
    short pl_dir;
    short em_dir;
    short pl_flag;
    short em_flag;

    pPl = DAT_004e6e60;
    switch (pEm->mRno3) {
    case 0:
        if (motion_no_get(pEm->mpMotion, 0) == 243) {
            pEm->mpMotion->set(1524, 0);
            pEm->mRno3 = 2;
        } else {
            if (!(pEm->mCtrl_attr & 0x80000000)) {
                Human_motion_set(pEm, 0, 10, 16);
            }
            pEm->mRno3++;
        }
        break;
    case 1:
        pl_dir = Dir_get(pPl->mPos[0], pPl->mPos[2], pEm->mPos[0], pEm->mPos[2]);
        em_dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pPl->mPos[0], pPl->mPos[2]);
        pl_flag = Dir_move(&pPl->mDir_y, pl_dir, 96);
        if (pEm->mCtrl_attr & 0x40000000) {
            em_flag = 0;
        } else {
            em_flag = Dir_move(&pEm->mDir_y, em_dir, 96);
        }
        if (!pl_flag && !em_flag) {
            pEm->mRno2++;
            pEm->mRno3 = 0;
        }
        break;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno3++;
        }
    case 3:
        pl_flag = Dir_move(&pPl->mDir_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pEm->mPos[0], pEm->mPos[2]), 96);
        if (!pl_flag && pEm->mRno3 == 3) {
            pEm->mRno2 = 4;
            pEm->mRno3 = 0;
        }
        break;
    }
}

#endif

// Recovered from em00.cpp: em00_damage_dead at 0x19a840, 812 bytes.

// Recovered from em00.cpp: em00_damage_dead at 0x19a840, 812 bytes.
// Death of an em00 enemy. On the first step it turns the body to face along
// a joint axis and starts the death motion: the face-up fall (0x580174, axis
// turned back 45 degrees) unless the current motion is one of the down or
// knock-back motions, which use the face-down fall (0x580175, opposite axis).
// When the motion ends it ends the damage state and resumes its controller.
// Always marks the enemy as dead-flagged (condition bit 8).

#ifndef RECOVERED_EM00_DAMAGE_DEAD_CPP
#define RECOVERED_EM00_DAMAGE_DEAD_CPP

#include "include/vu0.h"

class classEMNPC_CORE;
class classEM_CONTROLLER;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[48];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[122];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[44];
    float (*mpJnt_mat)[4];          // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[685];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[619];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[710];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
};

extern "C" short Dir_get(float, float, float, float);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" int Dir_diff_get(int, int);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void ctrl_resume(classEM_CONTROLLER *);

static inline int em00_down_motion_check(unsigned char no)
{
    switch (no) {
    case 128:
    case 142:
    case 131:
    case 135:
    case 117:
    case 115:
    case 119:
    case 121:
    case 120:
    case 137:
    case 118:
    case 211:
    case 224:
        return 1;
    }
    return 0;
}

void em00_damage_dead(classEMNPC_EX * pEm)
{
    classEM_CONTROLLER * pCtrl;
    short dir;

    pCtrl = pEm->mpCtrl;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mCondition2 |= 1;
        {
            sceVu0FVECTOR vec = {0.0f, 1.0f, 0.0f, 0.0f};
            sceVu0ApplyMatrix(vec, pEm->mpJnt_mat, vec);
            dir = Dir_get(0.0f, 0.0f, vec[0], vec[2]) & 0xfff;
            null_dir_y_hosei(pEm->mpMotion, dir);
            move_sub_rotate_y(pEm->mpMotion, Dir_diff_get(pEm->mAng_y, dir), 0);
        }
        if (!em00_down_motion_check(motion_no_get(pEm->mpMotion, 0))) {
            sceVu0FVECTOR vec = {0.0f, -1.0f, 0.0f, 0.0f};
            sceVu0ApplyMatrix(vec, pEm->mpJnt_mat, vec);
            dir = (Dir_get(0.0f, 0.0f, vec[0], vec[2]) - 512) & 0xfff;
            null_dir_y_hosei(pEm->mpMotion, dir);
            move_sub_rotate_y(pEm->mpMotion, Dir_diff_get(pEm->mAng_y, dir), 0);
            pEm->mpMotion->set(0x580174, 64);
        } else {
            sceVu0FVECTOR vec = {0.0f, 1.0f, 0.0f, 0.0f};
            sceVu0ApplyMatrix(vec, pEm->mpJnt_mat, vec);
            dir = Dir_get(0.0f, 0.0f, vec[0], vec[2]) & 0xfff;
            null_dir_y_hosei(pEm->mpMotion, dir);
            move_sub_rotate_y(pEm->mpMotion, Dir_diff_get(pEm->mAng_y, dir), 0);
            pEm->mpMotion->set(0x580175, 64);
        }
        pEm->mEmnpc_rno1++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mMuteki_flag = 0;
            damage_quit(pEm, 1);
            ctrl_resume(pCtrl);
        }
        break;
    }
    pEm->mCondition2 |= 8;
}

#endif

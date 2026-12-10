// Recovered from em09.cpp: em09_fall at 0x2ffff0, 388 bytes.
// em09 fall

// Recovered from em09.cpp: em09_fall at 0x2ffff0, 388 bytes.

// Recovered from em09.cpp: em09_fall at 0x2ffff0, 388 bytes.
// Enemy 09 fall (same code as npc01_fall). State 0: when the fall trigger is set, starts the fall motion
// and goes airborne; otherwise it snaps to the floor, updates the motion's
// floor plane, ends the damage and resumes the controller. State 1: falls
// with gravity until landing, then switches to main state 2.

#ifndef RECOVERED_EM09_FALL_CPP
#define RECOVERED_EM09_FALL_CPP

#include "include/vu0.h"

class classMOTION_BASE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);

    unsigned char _pad_4[0x1c];
    sceVu0FVECTOR mFloor_norm;      // +0x20
    int mFloor_flag;                // +0x30

    void plane_equational_value_get(float x, float y, float z);
};

class classEM_CONTROLLER {
public:
    void ctrl_resume(void);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x18];
    unsigned long mCondition2;      // +0x30
    unsigned long mCondition3;      // +0x38
    unsigned char _pad_40[0x50];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_BASE *mpMotion;     // +0x21c
    unsigned char _pad_220[0x24];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x280];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0xc7];
    sceVu0FVECTOR mFloor_norm;      // +0x590
    unsigned char _pad_5a0[0x198];
    int mEmnpc_rno0;                // +0x738
    unsigned char _pad_73c[0x2c4];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

class classCHARACTER : public classOBJ_MODEL {
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int type);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int Obstruct_floor_check(classCHARACTER *pChar, float *pHeight, float *floor_norm);
void Pos_set(classOBJ_MODEL *pObj, float spd_x, float spd_y, float spd_z);

void em09_fall(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;
    int flag;
    float y0;

    switch (pEm->mRno2) {
    case 0:
        if (pEm->mCondition3 & ((unsigned long)1 << 32)) {
            pEm->mpMotion->frame_add_set(2734, 80);
            pEm->mSpd_y = 0.0f;
            pEm->mJump_flag = 1;
            pEm->mCondition2 |= 0x20005;
            pEm->mRno2 = 1;
        } else {
            flag = Obstruct_floor_check(pEm, &y0, pEm->mFloor_norm);
            if (flag) {
                pEm->mPos[1] = y0;
                pEm->mJump_flag = 0;
            }
            if (pEm->mpMotion != 0) {
                pEm->mpMotion->mFloor_flag = flag;
                sceVu0CopyVector(pEm->mpMotion->mFloor_norm, pEm->mFloor_norm);
                pEm->mpMotion->plane_equational_value_get(pEm->mPos[0], pEm->mPos[1], pEm->mPos[2]);
            }
            pEm->damage_quit(1);
            pCtrl->ctrl_resume();
        }
        break;
    case 1:
        if (pEm->mJump_flag == 0) {
            pEm->mRno1 = 2;
            pEm->mRno2 = 0;
            pEm->mRno3 = 0;
            pEm->mEmnpc_rno0 = 4;
        } else {
            Pos_set(pEm, 0.0f, pEm->mSpd_y, 0.0f);
            pEm->mSpd_y -= 1.0f;
        }
        pEm->mCondition2 |= 0x20004;
        break;
    }
}

#endif

// Recovered from ctrl32.cpp: ctrl32_move_main at 0x3e6f70, 540 bytes.
// ctrl32 thrown object move

// Recovered from ctrl32.cpp: ctrl32_move_main at 0x3e6f70, 540 bytes.
// Moves controller 32's thrown object: keeps the last position, adds the
// speed and gravity, and checks the floor from the old height. On a floor
// hit it ends, plays the landing sound and makes effect 58 and a splash.
// When its hit sphere lands a blow it ends, plays the hit sound and makes
// effect 58 at the hit point. It also ends when the timer runs out.

#ifndef RECOVERED_CTRL32_MOVE_MAIN_CPP
#define RECOVERED_CTRL32_MOVE_MAIN_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x67];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned long mResult;          // +0x78
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[0xb];
    short mGuard;                   // +0x8c
    sceVu0FVECTOR mHitPos;          // +0x90
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

struct MODEL_WORK {
    unsigned char _pad_0[0x2b0];
    sceVu0FVECTOR mPos;             // +0x2b0
};

class classCHARACTER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    MODEL_WORK *mpWork;             // +0xe0
    unsigned char _pad_e4[0x514 - 0xe4];
    classCHARACTER *mpTgt;          // +0x514

};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOld;             // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x18c];
    float mSpd_x;                   // +0x240
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[4];
    float mRate_x;                  // +0x250
    float mRate_y;                  // +0x254
    float mRate_z;                  // +0x258
    unsigned char _pad_25c[0x14];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x10e];
    classCHARACTER *mpParent;       // +0x380
    classHIT mHit;                  // +0x384
};

class classADJ_SCR_MAN;

extern classADJ_SCR_MAN DAT_004c8a60;

int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *pMan, float *pos0, float *pos1,
                                    float (*is_pos)[4], float (*is_norm)[4]);
void se_call_setid_com(unsigned int no, unsigned int id, unsigned char group, unsigned char sub,
                       float *pos, unsigned int flg, signed char par0, unsigned char par1);
classEFFECT *Set_tbl_efc_pos(unsigned short no, unsigned short sub, unsigned int flag, float *pos);
classEFFECT *Set_scr_splash(float *pos, float *norm, unsigned int col, unsigned short size,
                            unsigned char kind);

void ctrl32_move_main(classCTRL *pCtrl)
{
    sceVu0FVECTOR pos;
    HIT_WORK *pHit;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    float ratio;
    classCHARACTER *pEm;

    pEm = pCtrl->mpParent;
    pCtrl->mOld[0] = pCtrl->mPos[0];
    pCtrl->mOld[1] = pCtrl->mPos[1];
    pCtrl->mOld[2] = pCtrl->mPos[2];
    pCtrl->mPos[0] += pCtrl->mSpd_x;
    pCtrl->mPos[1] += pCtrl->mSpd_y;
    pCtrl->mPos[2] += pCtrl->mSpd_z;
    pCtrl->mSpd_y += pCtrl->mRate_y;
    sceVu0CopyVector(vec, pCtrl->mPos);
    vec[1] = pCtrl->mOld[1];
    if (Adj_scr_floor_height_check_main(&DAT_004c8a60, vec, pCtrl->mPos, (float (*)[4])is_pos,
                                        (float (*)[4])is_norm)) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
        se_call_setid_com(0x2a31090b, (unsigned int)pEm, 2, pEm->mId, pCtrl->mPos, 0, 0, 0);
        // pos is not set on this path in the original.
        Set_tbl_efc_pos(58, 0, 1024, pos);
        Set_scr_splash(is_pos, is_norm, 0x4db36d2e, 640, 2);
        return;
    }
    pHit = pCtrl->mHit.get_hit_work_adr(0);
    if (pHit->mResult & 0x8000000000000000) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
        se_call_setid_com(0x2931090b, (unsigned int)pEm, 2, pEm->mId, pCtrl->mPos, 0, 0, 0);
        sceVu0CopyVector(pos, pCtrl->mHit.get_hit_work_adr(0)->mHitPos);
        ratio = 1.0f / pos[3];
        pos[0] *= ratio;
        pos[1] *= ratio;
        pos[2] *= ratio;
        pos[3] = 1.0f;
        Set_tbl_efc_pos(58, 0, 1024, pos);
    }
    if (--pCtrl->mTimer0 == 0) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    }
}

#endif

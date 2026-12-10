// Recovered from ctrl32.cpp: ctrl32_move_init at 0x3e7190, 504 bytes.
// ctrl32 throw init

// Recovered from ctrl32.cpp: ctrl32_move_init at 0x3e7190, 504 bytes.
// Starts controller 32's throw: registers a 70-radius hit sphere at its
// position, sets the hit parameters, starts a 180-frame timer, turns a
// forward speed of 4 by its heading, works out the upward speed that lands
// it on the parent's target under a gravity of 0.8, plays the throw sound
// on the parent and spawns effect 56.

#ifndef RECOVERED_CTRL32_MOVE_INIT_CPP
#define RECOVERED_CTRL32_MOVE_INIT_CPP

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
    unsigned char _pad_78[8];
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[0xb];
    short mGuard;                   // +0x8c
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4],
                           float rad0, float rad1, int hit_num, float time_div);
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

    float weapon_throw_spd_calc2(float *pos0, float *pos1, float spd_xz, float grav_y,
                                 float grav_z, float dist_min, float dist_max, float *pDist,
                                 int *pTime);
};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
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

void Vu0_make_matrix_Y(float (*m)[4], short ang);
void se_call_setid_com(unsigned int no, unsigned int id, unsigned char group, unsigned char sub,
                       float *pos, unsigned int flg, signed char par0, unsigned char par1);
classEFFECT *Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *ofs,
                                 unsigned char a, unsigned char b, unsigned int flag);

void ctrl32_move_init(classCTRL *pCtrl)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR spd = { 0.0f, 0.0f, 4.0f, 1.0f };
    classCHARACTER *pTgt;
    classCHARACTER *pEm;

    pEm = pCtrl->mpParent;
    pCtrl->mHit.init((classOBJ_MODEL *)pCtrl, 1);
    pCtrl->mHit.hit_work_set(0, 3, 0, &pCtrl->mPos, &pCtrl->mPos, 70.0f, 70.0f, 1, 1.0f);
    pCtrl->mHit.get_hit_work_adr(0)->mDamage = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mGuard = 10000;
    pCtrl->mHit.get_hit_work_adr(0)->mPower = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mHit_type = 8;
    pCtrl->mHit.get_hit_work_adr(0)->mFlag = 1;
    pCtrl->mHit.get_hit_work_adr(0)->mAttr = ((unsigned long)0xc000100 << 32) | 0x1002;
    pCtrl->mTimer0 = 180;
    pTgt = pCtrl->mpParent->mpTgt;
    Vu0_make_matrix_Y(mat, pCtrl->mDir_y);
    sceVu0ApplyMatrix(vec, mat, spd);
    pCtrl->mSpd_x = vec[0];
    pCtrl->mSpd_y = ((classCHARACTER *)pCtrl)->weapon_throw_spd_calc2(
        pCtrl->mPos, pTgt->mPos, 4.0f, 0.8f, 0.0f, 0.0f, 3.4028235e38f, 0, 0);
    pCtrl->mSpd_z = vec[2];
    pCtrl->mRate_x = 0.0f;
    pCtrl->mRate_y = -0.8f;
    pCtrl->mRate_z = 0.0f;
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
    se_call_setid_com(0x2831090b, (unsigned int)pEm, 2, pEm->mId, pEm->mpWork->mPos, 0, 0, 0);
    Set_all_tbl_efc_obj(56, (classOBJ_MODEL *)pCtrl, 0, 0, 129, 1024);
}

#endif

// Recovered from ctrl35.cpp: ctrl35_move_init at 0x3ea7b0, 384 bytes.

// Recovered from ctrl35.cpp: ctrl35_move_init at 0x3ea7b0, 384 bytes.
// Starts controller 35's move: registers a 150-radius hit sphere at its
// position, sets the hit parameters, starts a 120-frame timer, steps the
// controller 100 units backward along its heading and spawns effect 52 there.

#ifndef RECOVERED_CTRL35_MOVE_INIT_CPP
#define RECOVERED_CTRL35_MOVE_INIT_CPP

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
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
    void param_clear(int id);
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
    unsigned char _pad_b4[0x1bc];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x112];
    classHIT mHit;                  // +0x384
};

void Vu0_make_matrix_Y(float (*m)[4], short ang);
classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);

void ctrl35_move_init(classCTRL *pCtrl)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR offset = { 0.0f, 0.0f, -100.0f, 1.0f };

    pCtrl->mHit.init((classOBJ_MODEL *)pCtrl, 1);
    pCtrl->mHit.hit_work_set(0, 3, 0, &pCtrl->mPos, &pCtrl->mPos, 150.0f, 150.0f, 1, 1.0f);
    pCtrl->mHit.get_hit_work_adr(0)->mDamage = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mGuard = 10000;
    pCtrl->mHit.get_hit_work_adr(0)->mPower = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mHit_type = 5;
    pCtrl->mHit.get_hit_work_adr(0)->mFlag = 1;
    pCtrl->mHit.get_hit_work_adr(0)->mAttr = ((unsigned long)0xc000100 << 32) | 2;
    pCtrl->mHit.param_clear(0);
    pCtrl->mTimer0 = 120;
    Vu0_make_matrix_Y(mat, pCtrl->mDir_y);
    sceVu0ApplyMatrix(vec, mat, offset);
    pCtrl->mPos[0] += vec[0];
    pCtrl->mPos[1] += vec[1];
    pCtrl->mPos[2] += vec[2];
    Set_all_tbl_efc_pos(52, 0x400, pCtrl->mPos);
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif

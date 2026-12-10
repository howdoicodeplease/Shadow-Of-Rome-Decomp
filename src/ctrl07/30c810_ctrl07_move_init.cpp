// Recovered from ctrl07.cpp: ctrl07_move_init at 0x30c810, 380 bytes.
// big10 clean C

#ifndef RECOVERED_CTRL07_MOVE_INIT_CPP
#define RECOVERED_CTRL07_MOVE_INIT_CPP

// Recovered from ctrl07.cpp: ctrl07_move_init at 0x30c810.
#ifndef RECOVERED_ctrl07_move_init_CPP
#define RECOVERED_ctrl07_move_init_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x5f];
    void *mpOwner;                  // +0x60
    unsigned char _pad_64[4];
    short mDamage;                  // +0x68
    unsigned char _pad_6a[2];
    short mPower;                   // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[8];
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[0x2f];
    unsigned long mAttr2;           // +0xb0
};

class classHIT {
public:
    HIT_WORK *init(classOBJ_MODEL *pParent, int work_num);
    HIT_WORK *hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
    HIT_WORK *get_hit_work_adr(int id);
};

struct CTRL07_PARENT {
    unsigned char _pad_0;
    unsigned char m1;               // +0x01
    unsigned char _pad_2[0xe0 - 2];
    float (*mpJoint)[4];            // +0xe0
};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mRno4;            // +0x18
    unsigned char _pad_19[0x77];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x10];
    unsigned short mDir_b0;         // +0xb0
    unsigned short mDir_y;          // +0xb2
    unsigned char _pad_b4[0x1bc];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x10e];
    CTRL07_PARENT *mpParent;        // +0x380
    classHIT mHit;                  // +0x384
};

classEFFECT *Set_all_tbl_efc_dir(unsigned short no, unsigned int flag, float *pos, unsigned short dx, unsigned short dy);
void Set_sand_attack_efc(float *pos);

void ctrl07_move_init(classCTRL *pCtrl)
{
    pCtrl->mHit.init((classOBJ_MODEL *)pCtrl, 1);
    pCtrl->mHit.hit_work_set(0, 4, (int)pCtrl->mpParent, &pCtrl->mPos, &pCtrl->mPos, 10.0f, 10.0f, 1, 1.0f);
    pCtrl->mHit.get_hit_work_adr(0)->mAttr = ((unsigned long)0xc000180 << 32) | 0x200;
    pCtrl->mHit.get_hit_work_adr(0)->mpOwner = pCtrl->mpParent;
    pCtrl->mHit.get_hit_work_adr(0)->mDamage = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mPower = 0;
    pCtrl->mHit.get_hit_work_adr(0)->mHit_type = 5;
    pCtrl->mHit.get_hit_work_adr(0)->mFlag = 1;
    switch (pCtrl->mRno4) {
    case 0:
        Set_all_tbl_efc_dir(82, 1024, pCtrl->mPos, pCtrl->mDir_b0, pCtrl->mDir_y);
        break;
    case 1:
        Set_sand_attack_efc(pCtrl->mpParent->mpJoint[51]);
        if (pCtrl->mpParent->m1 == 0) {
            pCtrl->mHit.get_hit_work_adr(0)->mAttr2 = (unsigned long)256 << 32;
        }
        break;
    }
    pCtrl->mTimer0 = 15;
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif

#endif

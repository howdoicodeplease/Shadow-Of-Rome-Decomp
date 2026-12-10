// Recovered from wep_opt.cpp: Wp07_init_prog at 0x273780, 340 bytes.
// Wp07 init prog

// Recovered from wep_opt.cpp: Wp07_init_prog at 0x273780, 340 bytes.
// Weapon 07 setup: registers a 40 x 80 push-out box offset 40 units down,
// sets up its two hit works (the second carries the weapon and its attack
// attribute), and for type 44 clears condition bit 17, attaches effect 72
// and plays its start-up sound.

#ifndef RECOVERED_WP07_INIT_PROG_CPP
#define RECOVERED_WP07_INIT_PROG_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;
class classWORK_CORE;
struct ADJ_OBJ_WORK;

class classADJ_OBJ {
public:
    unsigned char _pad_0[1];
    ADJ_OBJ_WORK *init(classWORK_CORE *pParent, int work_num, unsigned int attr);
    ADJ_OBJ_WORK *work_set(sceVu0FVECTOR *pSize, sceVu0FMATRIX *pMat, sceVu0FVECTOR *pOffset);
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x5f];
    void *mpOwner;                  // +0x60
    unsigned char _pad_64[0xc];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x38];
    unsigned long mAttr2;           // +0xb0
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *get_hit_work_adr(int id);
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mKind;            // +0x1
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x8d];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1e0];
    classADJ_OBJ mAdj;              // +0x280
    unsigned char _pad_281[0x22f];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b1[0x3f];
    unsigned long mCondition;       // +0x4f0
};

classEFFECT *Set_all_tbl_efc_obj(unsigned short no, classOBJ_MODEL *pObj, float *ofs,
                                 unsigned char jnt, unsigned char type, unsigned int flag);
void se_call_setid_com(unsigned int id, unsigned int work, unsigned char kind, unsigned char type,
                       float *pos, unsigned int flag, signed char vol, unsigned char pan);

void Wp07_init_prog(classWEAPON *pWep)
{
    {
        sceVu0FVECTOR size = { 40.0f, 80.0f, 0.0f, 0.0f };
        sceVu0FVECTOR ofs = { 0.0f, -40.0f, 0.0f, 0.0f };

        pWep->mAdj.init((classWORK_CORE *)pWep, 1, 12352);
        pWep->mAdj.work_set(&size, 0, &ofs);
    }
    pWep->mHit.get_hit_work_adr(0)->mFlag = 0;
    pWep->mHit.get_hit_work_adr(1)->mFlag = 1;
    pWep->mHit.get_hit_work_adr(1)->mpOwner = pWep;
    pWep->mHit.get_hit_work_adr(1)->mAttr = ((unsigned long)0xa200300 << 32) | 0x1000000;
    pWep->mHit.get_hit_work_adr(0)->mAttr2 = (unsigned long)16 << 32;
    if (pWep->mType == 44) {
        pWep->mCondition &= ~(unsigned long)0x20000;
        Set_all_tbl_efc_obj(72, (classOBJ_MODEL *)pWep, 0, 0, 129, 1024);
        se_call_setid_com(0x2b2c0600, (unsigned int)pWep, pWep->mKind, pWep->mType, pWep->mPos, 0, 0, 0);
    }
}

#endif

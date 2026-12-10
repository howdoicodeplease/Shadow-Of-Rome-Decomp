// Recovered from omc3.cpp: omc3_wait at 0x3eb1a0, 440 bytes.

// Recovered from omc3.cpp: omc3_wait at 0x3eb1a0, 440 bytes.
// Object c3 waits to be hit. On a hit it plays the break effect at the hit
// point, raises its break event flag, moves to state (1, 1, 2), plays the
// break sound and effect, spawns its debris object and drops its lock-on
// point. Its lock-on point is registered every frame.

#ifndef RECOVERED_OMC3_WAIT_CPP
#define RECOVERED_OMC3_WAIT_CPP

#include "include/vu0.h"

class classEFFECT;
class classOBJ_MODEL;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

struct LOCKON_WORK {
    unsigned char mFlag;            // +0x0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

class classLOCKON {
public:
    LOCKON_WORK *get_hit_work_adr(int id);
};

class classLOCKON_MAN {
public:
    int lockon_entry(classLOCKON *pLock, unsigned char cancel);
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[3];
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x2dc];
    sceVu0FVECTOR mSet_pos;         // +0x390
    short mSet_rot[3];              // +0x3a0
    unsigned char _pad_3a6[0x8a];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x90];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x1e2];
    unsigned short mBreak_flag;     // +0x6b0

    int damage_check(unsigned int id, unsigned int flag);
};

extern unsigned int DAT_00552264[];
extern classWORK_MAN DAT_004e69e0;
extern classLOCKON_MAN DAT_004e7080;

classEFFECT *Set_all_tbl_efc_pos(unsigned short no, unsigned int flag, float *pos);
void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a3, signed char a4, unsigned char a5);

#define FLAG_SET(tbl, no) ((tbl)[(unsigned int)(no) >> 5] |= 1 << ((no) & 0x1f))

void omc3_wait(classOM *pOm)
{
    classOM *pOm2;
    float ratio;
    sceVu0FVECTOR pos;

    if (pOm->mFree3 != 0) {
        return;
    }
    switch (pOm->mRno3) {
    case 0:
        if (pOm->damage_check(0, 1)) {
            pOm->mMuteki_flag = 10;
            sceVu0CopyVector(pos, pOm->mHit.get_hit_work_adr(0)->mHit_pos);
            ratio = 1.0f / pos[3];
            pos[0] *= ratio;
            pos[1] *= ratio;
            pos[2] *= ratio;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(43, 0x800, pos);
            if (pOm->mBreak_flag) {
                FLAG_SET(DAT_00552264, pOm->mBreak_flag);
            }
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            se_call(0xc30b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
            Set_all_tbl_efc_pos(43, 0x800, pos);
            pOm2 = (classOM *)DAT_004e69e0.malloc(8, 196, 0, 0);
            if (pOm2 != 0) {
                sceVu0CopyVector(pOm2->mSet_pos, pOm->mPos);
                pOm2->mSet_rot[0] = 0;
                pOm2->mSet_rot[1] = pOm->mDir_y;
                pOm2->mSet_rot[2] = 0;
            }
            pOm->mLockon.get_hit_work_adr(0)->mFlag = 0;
        }
        break;
    case 1:
        break;
    }
    DAT_004e7080.lockon_entry(&pOm->mLockon, 0);
}

#endif

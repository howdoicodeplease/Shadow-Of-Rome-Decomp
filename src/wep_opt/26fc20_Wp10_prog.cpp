// Recovered from wep_opt.cpp: Wp10_prog at 0x26fc20, 1504 bytes.
// group3 clean C

#ifndef RECOVERED_WP10_PROG_CPP
#define RECOVERED_WP10_PROG_CPP

#include "include/vu0.h"

struct LIGHT_WORK {
    unsigned char id;               // +0x0
    unsigned char attr;             // +0x1
    unsigned char _pad_2[10];
    float intensity;                // +0xc
    unsigned char _pad_10[0x10];
    sceVu0FVECTOR pos;              // +0x20
};

enum LIGHT_ID { LIGHT_ID_0 };

class classLIGHT {
public:
    LIGHT_WORK *create(LIGHT_ID id, unsigned char pri);
    void remove(LIGHT_WORK *pLight);
};

struct HIT_WORK {
    unsigned char mOn;              // +0x0
    unsigned char _pad_1[0x5f];
    void *mpOwner;                  // +0x60
    unsigned char _pad_64[0xc];
    unsigned long mAttr;            // +0x70
    unsigned long mStatus;          // +0x78
    unsigned char mHit_type;        // +0x80
    unsigned char _pad_81[0xf];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x10];
    unsigned long mFlag;            // +0xb0
};

class classHIT {
public:
    unsigned char _pad_0[1];
    HIT_WORK *get_hit_work_adr(int id);
};

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;               // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
};

struct WP10_FREE {
    LIGHT_WORK *mpLight;            // +0x0
    unsigned char mSe_timer;        // +0x4
};

struct LIGHT_TBL {
    unsigned char _pad_0[4];
    void *mpData;                   // +0x4
};

class classWEAPON {
public:
    unsigned char m0;
    unsigned char mId;              // +0x1
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x11];
    unsigned char mMode;            // +0x14
    unsigned char _pad_15;
    unsigned char mRno;             // +0x16
    unsigned char _pad_17[4];
    unsigned char mFlag1b;          // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0x9d];
    unsigned char m181;             // +0x181
    unsigned char _pad_182[0x202];
    classCHARACTER *mpOwner;        // +0x384
    int m388;                       // +0x388
    unsigned char _pad_38c[0xb];
    signed char m397;               // +0x397
    signed char m398;               // +0x398
    unsigned char _pad_399[0x117];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b1[0x30];
    signed char m4e1;               // +0x4e1
    unsigned char _pad_4e2[0x5e];
    WP10_FREE mFree;                // +0x540
};

extern classLIGHT DAT_00503b80;
extern float DAT_00459500[];
extern unsigned int DAT_004e483c;
extern unsigned char *DAT_00504804;
extern classWEAPON *DAT_00507ecc;

extern "C" void *memcpy(void *, const void *, unsigned int);
unsigned int Set_torch_fire(float *ofs, classWEAPON *pPtr, unsigned char mat_no, unsigned char wait,
                            unsigned char seq, short z_ofs, unsigned short radius, unsigned char seq2,
                            float y_ofs);
void *Set_all_tbl_efc_pos(unsigned short no, unsigned int attr, float *pos);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
void Se_kill(unsigned int, unsigned int);

void Wp10_prog(classWEAPON *pWep)
{
    WP10_FREE *pF;
    classCHARACTER *pOwner;
    sceVu0FVECTOR pos;
    LIGHT_TBL *pTbl;

    pOwner = pWep->mpOwner;
    pF = &pWep->mFree;
    if (pWep->mMode == 2) {
        return;
    }
    if (pWep->m397 != 10) {
        pWep->m388 = 0;
    }
    if (pWep->m397 == 9) {
        if (pWep->m398 != 9) {
            pWep->mHit.get_hit_work_adr(0)->mOn = 0;
            pWep->mHit.get_hit_work_adr(1)->mOn = 0;
            pWep->mFlag1b = 1;
            if (pF->mpLight) {
                DAT_00503b80.remove(pF->mpLight);
                pF->mpLight = 0;
            }
            pos[0] = (pWep->mpWmat[0][3][0] + pWep->mpWmat[3][3][0]) / 2.0f;
            pos[1] = (pWep->mpWmat[0][3][1] + pWep->mpWmat[3][3][1]) / 2.0f;
            pos[2] = (pWep->mpWmat[0][3][2] + pWep->mpWmat[3][3][2]) / 2.0f;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(39, 1024, pos);
        }
        return;
    }
    switch (pWep->mRno) {
    case 0:
        Set_torch_fire(DAT_00459500, pWep, 0, 2, 7, -15, 4096, 0, 0.0f);
        if (DAT_004e483c & 0x80) {
            if ((pF->mpLight = DAT_00503b80.create((LIGHT_ID)2, 255))) {
                if (!DAT_00504804) {
                    pTbl = 0;
                } else {
                    pTbl = (LIGHT_TBL *)(DAT_00504804 + 20);
                }
                memcpy(pF->mpLight, pTbl->mpData, 64);
                pF->mpLight->attr &= ~1;
                pF->mpLight->intensity = 1.0f;
            }
        }
        pWep->mHit.get_hit_work_adr(0)->mOn = 0;
        pWep->mHit.get_hit_work_adr(1)->mOn = 0;
        pWep->mHit.get_hit_work_adr(1)->mpOwner = pWep;
        pWep->mHit.get_hit_work_adr(1)->mHit_type = 0;
        pWep->mHit.get_hit_work_adr(1)->mAttr = ((unsigned long)768 << 32) | 0x80000;
        pF->mSe_timer = 0;
        pWep->mFlag1b = 0;
        pWep->mRno = 1;
        break;
    case 1: {
        HIT_WORK *pHit = pWep->mHit.get_hit_work_adr(0);

        if (pHit && pHit->mOn && (pHit->mStatus & 0x8000000000000000) && (pHit->mStatus & 0xf0000000000000)) {
            sceVu0CopyVector(pos, pWep->mHit.get_hit_work_adr(0)->mPos);
            Set_all_tbl_efc_pos(16, 2048, pos);
        }
        if (!pWep->m181 || (pWep->m397 == 2 && (pOwner->mCondition & 0x11000008000000))) {
            pWep->mFlag1b = 2;
        } else {
            pWep->mFlag1b = 0;
        }
        if (pWep->m397 == 2 && (pOwner->mCondition & 0x40000000)) {
            if (pOwner->mpMotion->seq_get(0) & 0x40000000) {
                pWep->mHit.get_hit_work_adr(0)->mOn = 1;
                pWep->mHit.get_hit_work_adr(1)->mOn = 0;
            } else {
                pWep->mHit.get_hit_work_adr(0)->mOn = 0;
                pWep->mHit.get_hit_work_adr(1)->mOn = 1;
            }
        } else if (!pWep->m4e1) {
            pWep->mHit.get_hit_work_adr(0)->mOn = 0;
            pWep->mHit.get_hit_work_adr(1)->mOn = 1;
        } else {
            pWep->mHit.get_hit_work_adr(0)->mOn = 1;
            pWep->mHit.get_hit_work_adr(1)->mOn = 0;
        }
        if (DAT_00507ecc == pWep) {
            if (pF->mSe_timer != 255) {
                se_call_setid_com(0x5100600, (unsigned int)pWep, pWep->mId, pWep->mType, pWep->mPos, 4, 0, 0);
                pF->mSe_timer--;
            } else {
                se_call_setid_com(0x5100600, (unsigned int)pWep, pWep->mId, pWep->mType, pWep->mPos, 0, 0, 0);
                pF->mSe_timer = 60;
            }
        } else {
            Se_kill(0x5100600, (unsigned int)pWep);
            pF->mSe_timer = 255;
        }
        break;
    }
    }
    if (pF->mpLight) {
        sceVu0ApplyMatrix(pos, pWep->mpWmat[0], DAT_00459500);
        sceVu0CopyVector(pF->mpLight->pos, pos);
    }
    pWep->mHit.get_hit_work_adr(0)->mFlag &= 0xffbfffffffffffff;
    pWep->mHit.get_hit_work_adr(1)->mFlag &= 0xffbfffffffffffff;
    if (pWep->m397 == 2 && pWep->mpOwner && pWep->mpOwner->m1 == 0) {
        pWep->mHit.get_hit_work_adr(0)->mFlag |= 0x40000000000000;
        pWep->mHit.get_hit_work_adr(1)->mFlag |= 0x40000000000000;
    }
}

#endif

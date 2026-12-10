// Recovered from c_efc09.cpp: efc0900_sandsmoke_init at 0x1cf520, 1316 bytes.
// group2: dead col-anim arm is an inlined if(pHead) with pHead 0

// Recovered from c_efc09.cpp: classEFC09::efc0900_sandsmoke_init at 0x1cf520, 1316 bytes.
// Sand smoke effect init: picks a random packet, life and angle from the
// effect parameters, scatters the start position on X/Z, sets the speeds,
// fade values and the colour animation, then registers the effect colour.

#ifndef RECOVERED_EFC0900_SANDSMOKE_INIT_CPP
#define RECOVERED_EFC0900_SANDSMOKE_INIT_CPP

#include "include/vu0.h"

class classEFC_COLOR;
class classEFFECT;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;               // +0x2
};

struct EFC_PCKT_TABLE {
    unsigned char _pad_0[8];
    int mNo[1];                     // +0x8
};

struct EFC09_PARAM {
    unsigned char _pad_0;
    unsigned char mFade;            // +0x01
    unsigned char _pad_2[3];
    unsigned char mPckt_base;       // +0x05
    unsigned char mPckt_num;        // +0x06
    unsigned char mCol_no;          // +0x07
    unsigned char mCol_spd;         // +0x08
    unsigned char _pad_9;
    unsigned short mLife;           // +0x0a
    unsigned char _pad_c[4];
    unsigned int mCol;              // +0x10
    unsigned char _pad_14[4];
    float mSpd_y;                   // +0x18
    float mAcc_y;                   // +0x1c
    float mRange_x;                 // +0x20
    float mRange_z;                 // +0x24
};

struct EFC_COL_HEAD {
    unsigned char m0;
    unsigned char mLoop;
    unsigned char _pad_2[2];
    unsigned int mCol[256];
    unsigned char _pad_404[4];
};

class classEFC_COL_ANM {
public:
    unsigned char mAttr;
    unsigned char mSpd;
    unsigned char mStep;
    unsigned char mNo;
    unsigned int *mpCol;
};

class classEFC09 {
public:
    unsigned char _pad_0[16];
    unsigned short mFlag;           // +0x10
    unsigned char mActive;          // +0x12
    unsigned char mKind;            // +0x13
    unsigned char _pad_14[4];
    EFC_PCKT_TABLE *mpTable;        // +0x18
    EFC_PCKT_POLYGON *mpPckt;       // +0x1c
    unsigned int mCol;              // +0x20
    unsigned short mLife;           // +0x24
    unsigned short mRot;            // +0x26
    short mAlphaSub;                // +0x28
    unsigned char mWait;            // +0x2a
    unsigned char _pad_2b[0x4e - 0x2b];
    unsigned char mMode;            // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mStart;           // +0x50
    sceVu0FVECTOR mPos;             // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    sceVu0FVECTOR mAcc;             // +0x80
    int mFade;                      // +0x90
    int mAlpha;                     // +0x94
    int mAlpha_step;                // +0x98
    int mAlpha_cnt;                 // +0x9c
    unsigned char _pad_a0[0xac - 0xa0];
    classEFC_COL_ANM mAnm;          // +0xac
    EFC09_PARAM *mpPrm;             // +0xb4
    void efc0900_sandsmoke_init(float *pos);
};

class classEFC_COLOR {
public:
    void efc_col_set(classEFFECT *pEfc, unsigned int flag, unsigned int no);
};

extern classEFC_COLOR DAT_00568f50;
extern unsigned int DAT_004ec270;
extern float DAT_004272f0[64];
extern EFC_COL_HEAD *DAT_004e74b4;
extern EFC_COL_HEAD *DAT_004e74bc;

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline EFC_COL_HEAD *col_head_get_sys(int no)
{
    if (no < 8) {
        return &DAT_004e74b4[no];
    }
    no -= 8;
    return &DAT_004e74bc[no];
}

static inline int col_anm_set(classEFC_COL_ANM *pAnm, unsigned short Param)
{
    EFC_COL_HEAD *pHead;
    unsigned char spd;
    unsigned char step;

    pHead = col_head_get_sys((unsigned char)Param);
    spd = (Param & 0xf0) >> 4;
    step = (Param & 0xf00) >> 8;
    pAnm->mAttr = pHead->mLoop ? 192 : 64;
    pAnm->mSpd = spd > 4 ? 1 : 1 << (4 - spd);
    if (step == 0) {
        pAnm->mAttr |= 1;
    } else {
        pAnm->mAttr |= step & 0xf;
    }
    pAnm->mStep = pAnm->mAttr & 0xf;
    pAnm->mpCol = pHead->mCol;
    {
        unsigned int mask;

        mask = 255 >> ((pAnm->mAttr & 0x30) >> 4);
        pAnm->mNo = 0;
        switch ((unsigned char)((Param & 0xc000) >> 14)) {
        case 1:
            pAnm->mNo = 0;
            break;
        case 2:
            pAnm->mNo = (mask >> 1) + 1;
            break;
        case 3:
            pAnm->mNo = 0;
            break;
        }
        return pAnm->mpCol[pAnm->mNo] & 0xffffff;
    }
}

static inline void col_anm_init(classEFC_COL_ANM *pAnm, EFC_COL_HEAD *pHead, unsigned short Param)
{
    unsigned char spd;
    unsigned char step;

    if (pHead) {
        spd = (Param & 0xf0) >> 4;
        step = (Param & 0xf00) >> 8;
        pAnm->mAttr = pHead->mLoop ? 128 : 0;
        pAnm->mSpd = spd > 4 ? 1 : 1 << (4 - spd);
        if (step == 0) {
            pAnm->mAttr |= 1;
        } else {
            pAnm->mAttr |= step & 0xf;
        }
        pAnm->mStep = pAnm->mAttr & 0xf;
        pAnm->mpCol = pHead->mCol;
        pAnm->mNo = 0;
    } else {
        pAnm->mAttr = 0;
        pAnm->mpCol = 0;
        pAnm->mNo = 0;
    }
}

static inline void col_alpha_set(unsigned int *pCol, unsigned char a)
{
    ((unsigned char *)pCol)[3] = a;
}

void classEFC09::efc0900_sandsmoke_init(float *pos)
{
    unsigned short param;
    float *pFrnd;

    mMode = 1;
    mFlag |= 0x1f;
    mKind = 0;
    mActive = 1;
    mpPckt = (EFC_PCKT_POLYGON *)((int *)mpTable + mpTable->mNo[RAND_STEP() % mpPrm->mPckt_num + mpPrm->mPckt_base]);
    mWait = mpPckt->m2;
    mLife = (RAND_STEP() & 0x1f) + mpPrm->mLife;
    mRot = RAND_STEP() & 0xfff;
    mAlphaSub = -10;
    mCol = mpPrm->mCol;
    pFrnd = DAT_004272f0;
    ((float *)0x70000000)[0] = mpPrm->mRange_x * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
    ((float *)0x70000000)[1] = 0.0f;
    ((float *)0x70000000)[2] = mpPrm->mRange_z * (pFrnd[RAND_STEP() & 0x3f] - 0.5f);
    ((float *)0x70000000)[3] = 0.0f;
    sceVu0AddVector(mStart, (float *)0x70000000, pos);
    sceVu0CopyVector(mPos, mStart);
    mSpd[0] = 0.0f;
    mSpd[1] = mpPrm->mSpd_y;
    mSpd[2] = 0.0f;
    mAcc[0] = 0.0f;
    mAcc[1] = mpPrm->mAcc_y;
    mAcc[2] = 0.0f;
    mFade = mpPrm->mFade;
    mAlpha = ((unsigned char *)&mCol)[3];
    ((unsigned char *)&mCol)[3] = mAlpha_cnt = 0;
    mAlpha_step = (unsigned int)(mAlpha << 24) / (unsigned char)mpPrm->mFade;
    if (mpPrm->mCol_no != 255) {
        param = (mpPrm->mCol_no & 0xf) | 0x1000 | ((mpPrm->mCol_spd >> 4) & 0xf) << 4 | (mpPrm->mCol_spd & 0xf) << 8;
        mCol = (mCol & 0xff000000) | col_anm_set(&mAnm, param);
    } else {
        col_anm_init(&mAnm, 0, 0);
    }
    DAT_00568f50.efc_col_set((classEFFECT *)this, 0x2000001, 0);
}

#endif

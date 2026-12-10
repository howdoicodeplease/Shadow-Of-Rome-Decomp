// Recovered from c_audience.cpp: Audience000 at 0x1fad50, 820 bytes.
// for (n=0,p=..,i=0) count loop; second loop own block-scope j

#ifndef RECOVERED_AUDIENCE000_CPP
#define RECOVERED_AUDIENCE000_CPP

#include "include/vu0.h"

class classWORK_MAN;

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    sceVu0FVECTOR mPos;             // +0x40
};

class classPLAYER {
public:
    unsigned char _pad_0[0x50];
    classMODEL mModel;              // +0x50
};

struct AUD_DATA {
    unsigned int mSe;               // +0x0
    unsigned char _pad_4[6];
    unsigned char mBit;             // +0xa
};

struct AUDIENCE_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[2];
    unsigned char mRno0;            // +0x4
    unsigned char mRno1;            // +0x5
    unsigned char mRno2;            // +0x6
    unsigned char mRno3;            // +0x7
    unsigned char _pad_8[3];
    unsigned char mAttr;            // +0xb
    unsigned char _pad_c[2];
    short mTimer;                   // +0xe
    unsigned char _pad_10[2];
    short mTime;                    // +0x12
    unsigned char _pad_14[0x30 - 0x14];
    unsigned long mSe_flag;         // +0x30
    unsigned char _pad_38[8];
    sceVu0FVECTOR mPos;             // +0x40
    AUD_DATA *mpData;               // +0x50
    unsigned char _pad_54[0x60 - 0x54];
};

extern classWORK_MAN DAT_004e69e0;
extern AUDIENCE_WORK DAT_004fe930[32];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int Audience000(AUDIENCE_WORK * pAd)
{
    classMODEL * pMd;
    AUD_DATA * pData;
    float * pPos;
    int i;
    int n;
    AUDIENCE_WORK * p;
    AUDIENCE_WORK * pFar;
    float dist;
    float max_dist;

    pMd = &get_pl_work_adr(&DAT_004e69e0, 0, 0)->mModel;
    pData = pAd->mpData;
    if (pAd->mAttr & 2) pPos = 0;
    else pPos = pAd->mPos;
    switch (pAd->mRno0) {
    case 0:
        pAd->mRno0++;
        if (pAd->mKind == 1) pAd->mTimer = pAd->mTime >> 4;
        else pAd->mTimer = -1;
        pAd->mSe_flag = 0;
        if (pData) {
            se_call(pData->mSe, 0xff00, pPos, 0, 0, 0);
            pAd->mSe_flag |= 1 << pData->mBit;
        } else {
            se_call((pAd->mKind << 24) | 0x500, 0xff00, pPos, 0, 0, 0);
        }
        break;
    case 1:
        if (pAd->mAttr & 1) {
            if (pData) se_call(pData->mSe, 0xff00, pPos, 4, 0, 0);
            else se_call((pAd->mKind << 24) | 0x500, 0xff00, pPos, 4, 0, 0);
        }
        if (pAd->mTimer < 0) break;
        for (n = 0, p = DAT_004fe930, i = 0; i < 32; i++, p++) {
            if (p->mFlag) n++;
        }
        if (n > 6) {
            int j;
            for (j = 0, p = DAT_004fe930; j < 32; j++, p++) {
                if (p->mFlag) {
                    dist = (p->mPos[0] - pMd->mPos[0]) * (p->mPos[0] - pMd->mPos[0])
                         + (p->mPos[2] - pMd->mPos[2]) * (p->mPos[2] - pMd->mPos[2]);
                    if (!(dist <= max_dist)) {
                        max_dist = dist;
                        pFar = p;
                    }
                }
            }
            if (pAd == pFar) {
                pAd->mRno0++;
                pAd->mRno1 = 0;
                pAd->mRno2 = 0;
                pAd->mRno3 = 0;
            }
        }
        if (pAd->mTimer > 0) {
            pAd->mTimer--;
        } else {
            pAd->mRno0 = 3;
            pAd->mRno1 = 0;
            pAd->mRno2 = 0;
            pAd->mRno3 = 0;
        }
        break;
    case 2:
        switch (pAd->mRno1) {
        case 0:
            pAd->mRno1++;
            if (pAd->mTimer > 60) pAd->mTimer = 60;
        case 1:
            if (pAd->mTimer > 0) {
                pAd->mTimer--;
            } else {
                pAd->mRno0++;
                pAd->mRno1 = 0;
                pAd->mRno2 = 0;
                pAd->mRno3 = 0;
            }
            break;
        }
        break;
    case 3:
        {
        AUDIENCE_WORK * q;
        int j;
        for (q = DAT_004fe930, j = 0; j < 32; j++, q++) {
            if (q == pAd) {
                q->mFlag = 0;
                break;
            }
        }
        }
        break;
    }
    return 0;
}

#endif

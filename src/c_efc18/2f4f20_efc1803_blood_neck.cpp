// Recovered from c_efc18.cpp: efc1803_blood_neck at 0x2f4f20, 1516 bytes.
// big10 clean C

#ifndef RECOVERED_EFC1803_BLOOD_NECK_CPP
#define RECOVERED_EFC1803_BLOOD_NECK_CPP

#include "include/vu0.h"

class classEFC_PCKT_SYS;
class classEFFECT;
struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[8];
    unsigned int m08;               // +0x08
    unsigned char _pad_c[4];
    unsigned char m10;              // +0x10
    unsigned char m11;              // +0x11
    unsigned char m12;              // +0x12
    unsigned char _pad_13;
    unsigned int *m14;              // +0x14
    union {
        unsigned int m18;           // +0x18
        unsigned char m18b[4];
    };
    unsigned int m1c;               // +0x1c
    sceVu0FVECTOR m20;              // +0x20
    sceVu0FVECTOR m30;              // +0x30
};

struct EFC18_OYA {
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1[0xe0 - 1];
    sceVu0FMATRIX *mpMat;           // +0xe0
};

struct EFC18_SPIN {
    sceVu0FVECTOR mVec;             // +0x00
    short mRot[8];                  // +0x10
};

class classEFC18 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    unsigned int *mpEfd;            // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;             // +0x20
    unsigned short mAng;            // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno2;            // +0x2c
    unsigned char _pad_2d[0xb];
    classEFC_PCKT_SYS *mpData;      // +0x38
    unsigned char _pad_3c[4];
    EFC18_OYA *mpOya;               // +0x40
    unsigned char _pad_44[0x4c];
    unsigned int mTimer;            // +0x90
    unsigned char _pad_94[0xc];
    sceVu0FVECTOR mOfs;             // +0xa0
    unsigned int mFlag;             // +0xb0
    unsigned int mTimer2;           // +0xb4
    unsigned short mWait;           // +0xb8
    unsigned char _pad_ba;
    unsigned char mCnt;             // +0xbb

    void efc1803_blood_neck(void);
};

extern float DAT_004272f0[];
extern EFC18_SPIN DAT_004664a0[];

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON *call(classEFC_PCKT_SYS *);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
unsigned int efc1803_pckt_move(EFC_PCKT_HEAD *pHead);
void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a, signed char b, unsigned char c);
void Vu0_make_matrix_YXZ(float (*m)[4], short *rot);
void Vu0_make_matrix_Y(float (*m)[4], short rot);
void Vu0_make_matrix_X(float (*m)[4], short rot);
void Set_splash(float *pos, float *vec, float scale, unsigned short id, unsigned char type);

#define RAND() (*(unsigned int *)0x4ec274 = \
    ((*(unsigned int *)0x4ec274 << 1) + (*(unsigned int *)0x4ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR0 ((float *)0x70000000)
#define SPR1 ((float *)0x70000010)
#define SPR_M0 ((float (*)[4])0x70000200)
#define SPR_M1 ((float (*)[4])0x70000240)

#define RAND2() (*(unsigned int *)0x4ec270 =     ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline unsigned char rand_type(void)
{
    return !(RAND2() & 3);
}

void classEFC18::efc1803_blood_neck(void)
{
    classEFC_PCKT_SYS *pSys;
    EFC_PCKT_POLYGON *pPckt;

    if (mpOya->mFlag & 0x18) {
        mStatus |= 0x8000;
        return;
    }
    switch (mRno2) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 64, 0)) {
            mStatus |= 0x8000;
            return;
        }
        mRno2 = 1;
        se_call(0xd000400, (unsigned int)this, 0, 0, 0, 0);
    case 1:
        if (mTimer <= 256) {
            mTimer = ((RAND() & 0xf) + 1) << 8;
            mRno2 = 2;
            break;
        }
        mTimer -= 256;
        if (mTimer2 <= 256) {
            mTimer2 = 25600;
            break;
        }
        mTimer2 -= 256;
        if (mWait <= 256U) {
            mWait = 512;
            pSys = mpData;
            Vu0_make_matrix_YXZ(SPR_M1, DAT_004664a0[(mFlag >> 6) & 0x3f].mRot);
            sceVu0MulMatrix(SPR_M0, mpOya->mpMat[mFlag & 0x3f], SPR_M1);
            Vu0_make_matrix_Y(SPR_M1, (RAND() & 0x1ff) - 256);
            sceVu0MulMatrix(SPR_M0, SPR_M0, SPR_M1);
            Vu0_make_matrix_X(SPR_M1, (RAND() & 0x1ff) - 256);
            sceVu0MulMatrix(SPR_M0, SPR_M0, SPR_M1);
            if ((pPckt = call(pSys)) != 0) {
                pPckt->m12 = 1;
                pPckt->m18 = mRgba;
                pPckt->m08 = pPckt->m18b[3] << 8;
                pPckt->m1c = mAng + (RAND() & 0xfff0000);
                pPckt->m10 = 1;
                pPckt->m14 = mpEfd + mpEfd[(RAND() & 1) + 3];
                pPckt->m11 = ((unsigned char *)pPckt->m14)[2];
                sceVu0ScaleVector(SPR0, DAT_004664a0[(mFlag >> 6) & 0x3f].mVec, 0.5f + DAT_004272f0[RAND() & 0x3f]);
                sceVu0ApplyMatrix(pPckt->m30, SPR_M0, SPR0);
                sceVu0ApplyMatrix(SPR0, mpOya->mpMat[mFlag & 0x3f], mOfs);
                SPR1[0] = DAT_004272f0[RAND() & 0x3f] - 0.5f;
                SPR1[1] = DAT_004272f0[(RAND() >> 6) & 0x3f] - 0.5f;
                SPR1[2] = DAT_004272f0[(RAND() >> 12) & 0x3f] - 0.5f;
                *(int *)0x7000001c = 0;
                sceVu0AddVector(pPckt->m20, SPR0, SPR1);
                if (--mCnt == 0) {
                    mCnt = 6;
                    sceVu0ScaleVector(SPR0, pPckt->m30, 2.5f);
                    Set_splash(pPckt->m20, SPR0, -0.5f, (RAND2() & 0x3f) + 416, rand_type());
                }
            }
        } else {
            mWait -= 256;
        }
        break;
    case 2:
        break;
    }
    pSys = mpData;
    *(EFC18_SPIN **)0x700002e4 = &DAT_004664a0[(mFlag >> 6) & 0x3f];
    if (!move(pSys, (void *)efc1803_pckt_move) && mRno2 == 2) {
        mStatus |= 0x8000;
        return;
    }
}

#endif

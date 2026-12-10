// Recovered from c_efc05.cpp: efc050e_blood_whip2 at 0x196da0, 516 bytes.
// group3 clean C

#ifndef RECOVERED_EFC050E_BLOOD_WHIP2_CPP
#define RECOVERED_EFC050E_BLOOD_WHIP2_CPP

#include "include/vu0.h"

class classCHARACTER;
class classWEAPON;

struct EFC_VTX {
    unsigned char mNum;             // +0x0
    unsigned char mAlpha;           // +0x1
    unsigned char _pad_2[2];
    sceVu0FVECTOR *mpV;             // +0x4
};

class classEFFECT {
public:
    int vertex_malloc(unsigned int);
    void vertex_move(unsigned int);
};

class classEFC05 : public classEFFECT {
public:
    unsigned char _pad_0[4];
    unsigned int mId;               // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x11];
    unsigned char mAlpha;           // +0x23
    unsigned char _pad_24[8];
    unsigned char mRno;             // +0x2c
    unsigned char _pad_2d[0xb];
    EFC_VTX *mpVtx;                 // +0x38
    unsigned char _pad_3c[0x14];
    sceVu0FVECTOR mPos;             // +0x50
    sceVu0FVECTOR mPos_old;         // +0x60
    sceVu0FVECTOR mSpd;             // +0x70
    sceVu0FVECTOR mAcc;             // +0x80
    classCHARACTER *mpChar;         // +0x90
    classWEAPON *mpWep;             // +0x94
    unsigned int mFlag;             // +0x98

    void efc050d_blood_whip_init(classCHARACTER * pChar, classWEAPON * pWep, unsigned int flag);
    void efc050e_blood_whip2();
};

class classEFC_SYS_COMMON {
public:
    classEFC05 *call(unsigned long);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern "C" void ext_00103268(float *, float *, float);
extern "C" void ext_00103220(float *, float *, float *);

void classEFC05::efc050e_blood_whip2()
{
    switch (mRno) {
    case 0:
        if (!vertex_malloc(0x17f0803)) {
            mStatus |= 0x8000;
            return;
        }
        mRno = 1;
        break;
    case 1:
        mRno = 2;
        break;
    case 2:
        if (mAlpha >= 15) {
            mAlpha -= 15;
        } else {
            classCHARACTER *pChar;
            classWEAPON *pWep;
            unsigned int flag;
            unsigned int i;
            unsigned long id;
            flag = mFlag;
            pWep = mpWep;
            pChar = mpChar;
            id = (((unsigned long)mId & 0xffffffff) << 32) | 2;
            for (i = 0; i < 10; i++) {
                classEFC05 *p;
                if ((p = DAT_004e7490.call(id)) != 0) p->efc050d_blood_whip_init(pChar, pWep, flag);
            }
            mRno = 3;
        }
        mpVtx->mAlpha = mAlpha;
        break;
    case 3:
        mStatus |= 0x8000;
        break;
    }
    if (mRno == 1) {
        EFC_VTX *v = mpVtx;
        if (v) {
            sceVu0FVECTOR tmp;
            int n = v->mNum;
            for (int i = 0; i <= n; i++) {
                ext_00103268(tmp, mSpd, (float)(i + 3));
                ext_00103220(v->mpV[n - i], mPos, tmp);
            }
            ext_00103220(mPos, mPos, tmp);
        }
    } else {
        vertex_move(0);
    }
}

#endif

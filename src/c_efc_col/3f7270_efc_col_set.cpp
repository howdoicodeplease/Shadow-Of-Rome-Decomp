// Recovered from c_efc_col.cpp: efc_col_set at 0x3f7270, 384 bytes.
// group2: Vu0IntToFloat on the colour bytes, work_no >= 2

// classEFC_COLOR::efc_col_set at 0x3f7270, 384 bytes.

#ifndef RECOVERED_EFC_COL_SET_CPP
#define RECOVERED_EFC_COL_SET_CPP

#include "include/vu0.h"

struct EFC_COL_MUL {
    float mR;                       // +0x0
    float mG;                       // +0x4
    float mB;                       // +0x8
    float mA;                       // +0xc
};

class classEFFECT {
public:
    unsigned char _pad_0[0x20];
    unsigned char mR;               // +0x20
    unsigned char mG;               // +0x21
    unsigned char mB;               // +0x22
    unsigned char mA;               // +0x23
};

class classEFC_COLOR {
public:
    unsigned int mCol[5];           // +0x0
    EFC_COL_MUL mMul[11];           // +0x14
    void efc_col_set(classEFFECT *pEfc, unsigned int col_type, unsigned int work_no);
};

void classEFC_COLOR::efc_col_set(classEFFECT *pEfc, unsigned int col_type, unsigned int work_no)
{
    int val;
    int type;

    switch (col_type & 0xff000000) {
    case 0:
        *(unsigned int *)&pEfc->mR = mCol[col_type];
        break;
    case 0x2000000:
        type = col_type & 0xffffff;
        if (type == 1 && work_no >= 2)
            type = 10;
        val = mMul[type].mR * Vu0IntToFloat(pEfc->mR);
        if (val > 255) val = 255;
        pEfc->mR = val;
        val = mMul[type].mG * Vu0IntToFloat(pEfc->mG);
        if (val > 255) val = 255;
        pEfc->mG = val;
        val = mMul[type].mB * Vu0IntToFloat(pEfc->mB);
        if (val > 255) val = 255;
        pEfc->mB = val;
        val = mMul[type].mA * Vu0IntToFloat(pEfc->mA);
        if (val > 127) val = 127;
        pEfc->mA = val;
        break;
    }
}

#endif

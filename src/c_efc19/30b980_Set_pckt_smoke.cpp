// Recovered from c_efc19.cpp: Set_pckt_smoke at 0x30b980, 308 bytes.
// Set_pckt_smoke: EFC19 request built from attr 0x4008 and the type table byte

// Recovered from c_efc19.cpp: Set_pckt_smoke at 0x30b980, 308 bytes.
// Requests an EFC19 smoke effect whose attribute comes from the type's
// parameter entry, copies the optional offset, stores owner, position,
// flag fields and the parameter entry, then runs its smoke init. Returns
// the effect, or 0 if allocation or init fails.

#ifndef RECOVERED_SET_PCKT_SMOKE_CPP
#define RECOVERED_SET_PCKT_SMOKE_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classEFFECT;

struct EFC19_PARAM {
    unsigned char _pad_0[4];
    unsigned char mAttr;            // +0x4
    unsigned char _pad_5[0x1f];
};

class classEFC19 {
public:
    unsigned char _pad_0[0x2f];
    unsigned char mType;            // +0x2f
    unsigned char _pad_30[0x10];
    classOBJ_MODEL *mpObj;          // +0x40
    unsigned char _pad_44[0x4c];
    sceVu0FVECTOR mOffset;          // +0x90
    float (*mpPos)[4];              // +0xa0
    unsigned char _pad_a4[4];
    int mType2;                     // +0xa8
    EFC19_PARAM *mpParam;           // +0xac
    unsigned int mFlag;             // +0xb0
    unsigned int mFlag2;            // +0xb4

    int efc1900_smoke_init();
};

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long req);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern EFC19_PARAM DAT_00469b20[];

classEFFECT *Set_pckt_smoke(classOBJ_MODEL *pObj, float *offset, unsigned int flag,
                            float (*pos)[4], unsigned char type)
{
    unsigned int attr;
    classEFC19 *pEfc;

    attr = 0x4008;
    if ((pEfc = (classEFC19 *)DAT_004e7490.call((((unsigned long)attr & 0xffffffffUL) << 32) | (0x190000 | (unsigned long)DAT_00469b20[type].mAttr))) != 0) {
        if (offset != 0) {
            sceVu0CopyVector(pEfc->mOffset, offset);
        }
        pEfc->mpPos = pos;
        pEfc->mOffset[3] = 1.0f;
        pEfc->mpObj = pObj;
        pEfc->mFlag = flag & 0x3f;
        pEfc->mFlag2 = (flag >> 6) & 3;
        pEfc->mType = type;
        pEfc->mpParam = &DAT_00469b20[type];
        pEfc->mType2 = type;
        if (pEfc->efc1900_smoke_init() != 0) {
            return (classEFFECT *)pEfc;
        }
    }
    return 0;
}

#endif

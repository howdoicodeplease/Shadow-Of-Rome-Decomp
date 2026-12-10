// Recovered from c_efc1b.cpp: Set_shield_oil at 0x320310, 284 bytes.
// switch: case 0x30+default before case 0x31

// Recovered from c_efc1b.cpp: Set_shield_oil at 0x320310, 284 bytes.
// Shield kind 1 for weapon 0x31, else 0; size and time from the table at 0x46b250.

#ifndef RECOVERED_SET_SHIELD_OIL_CPP
#define RECOVERED_SET_SHIELD_OIL_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

class classEFC1B {
public:
    unsigned char _pad_0[0x10];
    unsigned short flag;
    unsigned char m12;
    unsigned char m13;
    unsigned char _pad_14[0x20 - 0x14];
    unsigned int color;
    short m24;
    unsigned char _pad_26[2];
    short m28;
    unsigned char _pad_2a[0x2c - 0x2a];
    unsigned char m2C;
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL* pObj;
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR pos;
    unsigned char _pad_60[0x90 - 0x60];
    sceVu0FVECTOR ofs;
    unsigned char _pad_a0[0xa1 - 0xa0];
    unsigned char mA1;
    unsigned char mA2;
    unsigned char mA3;
    unsigned char _pad_a4[0xac - 0xa4];
    float rad;
    unsigned int time;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

struct SHIELD_OIL_TBL {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    char pad4[8];
};

extern SHIELD_OIL_TBL DAT_0046b250[];

unsigned int Set_shield_oil(classOBJ_MODEL* pObj, unsigned char wep_id)
{
    classEFC1B* pEfc;
    unsigned int ret;
    if (pObj == 0) {
        ret = 0;
    } else {
        pEfc = (classEFC1B*)DAT_004e7490.call((unsigned long)0x800 << 32 | 0x51b0002);
        if (pEfc != 0) {
            pEfc->pObj = pObj;
            switch (wep_id) {
            case 0x30:
            default:
                pEfc->mA3 = 0;
                break;
            case 0x31:
                pEfc->mA3 = 1;
                break;
            }
            pEfc->flag |= 1;
            pEfc->color = 0x7f7f7f7f;
            pEfc->m13 = 0;
            pEfc->m2C = 0;
            pEfc->m12 = 1;
            pEfc->m28 = -20;
            pEfc->mA1 = DAT_0046b250[pEfc->mA3].m1 * 9;
            pEfc->m24 = DAT_0046b250[pEfc->mA3].m2;
            ret = 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

#endif

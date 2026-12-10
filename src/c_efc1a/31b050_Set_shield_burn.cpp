// Recovered from c_efc1a.cpp: Set_shield_burn at 0x31b050, 332 bytes.
// switch: zero cases+default first

// Recovered from c_efc1a.cpp: Set_shield_burn at 0x31b050, 332 bytes.
// if/else on each test gives two return-0 tails

#ifndef RECOVERED_SET_SHIELD_BURN_CPP
#define RECOVERED_SET_SHIELD_BURN_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

struct BODY_BURN_TBL {
    signed char mat;
    unsigned char _pad_1[3];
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
    unsigned char _pad_60[0x91 - 0x60];
    unsigned char m91;
    unsigned char m92;
    unsigned char m93;
    unsigned short m94;
    unsigned char _pad_96[0x98 - 0x96];
    BODY_BURN_TBL* pTbl;
};

class classEFC_SYS_COMMON {
public:
    void* call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

struct SHIELD_BURN_TBL {
    unsigned char m0;
    unsigned char m1;
    unsigned short m2;
    char pad4[8];
};

extern SHIELD_BURN_TBL DAT_0046b200[];

unsigned int Set_shield_burn(classOBJ_MODEL* pObj, unsigned char wep_id)
{
    classEFC1B* pEfc;
    unsigned int ret;
    if (pObj == 0) {
        ret = 0;
    } else {
        pEfc = (classEFC1B*)DAT_004e7490.call(0x21a0007);
        if (pEfc != 0) {
            pEfc->pObj = pObj;
            switch (wep_id) {
            case 0x30:
            case 0xa1:
            case 0xae:
            default:
                pEfc->m93 = 0;
                break;
            case 0x31:
            case 0x92:
            case 0x95:
                pEfc->m93 = 1;
                break;
            }
            pEfc->flag |= 1;
            pEfc->color = 0x8483a2;
            pEfc->m13 = 0;
            pEfc->m2C = 0;
            pEfc->m12 = 1;
            pEfc->m28 = -20;
            pEfc->m91 = DAT_0046b200[pEfc->m93].m1 * 26;
            pEfc->m94 = DAT_0046b200[pEfc->m93].m2;
            ret = 1;
        } else {
            ret = 0;
        }
    }
    return ret;
}

#endif

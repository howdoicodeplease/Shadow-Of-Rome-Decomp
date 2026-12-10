// Recovered from c_efc1c.cpp: Set_water_splash at 0x330d50, 320 bytes.
// Set_water_splash

#ifndef RECOVERED_SET_WATER_SPLASH_CPP
#define RECOVERED_SET_WATER_SPLASH_CPP

// Set_water_splash at 0x330d50 (320 bytes, c_efc1c.cpp).

class classEFC_COLOR;
class classEFC_SYS_COMMON;
class classEFFECT;
class classOBJ_MODEL;

struct BODY_BURN_TBL {
    signed char mJnt;
    unsigned char _pad_1[3];
};

class classEFC1C {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;    // +0x10
    unsigned char m12;         // +0x12
    unsigned char m13;         // +0x13
    unsigned char _pad_14[0x28 - 0x14];
    short m28;                 // +0x28
    unsigned char _pad_2a[2];
    unsigned char m2c;         // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL * mpObj;    // +0x40
    unsigned char _pad_44[0x91 - 0x44];
    unsigned char m91;         // +0x91
    unsigned char _pad_92;
    unsigned char mTbl_num;    // +0x93
    unsigned char mEfc_no;     // +0x94
    unsigned char _pad_95[3];
    BODY_BURN_TBL * mpTbl;     // +0x98
    unsigned char _pad_9c[0xa4 - 0x9c];
    unsigned int mClothes;     // +0xa4
};

extern unsigned char DAT_004e7490[];
extern unsigned char DAT_00568f50[];

extern "C" classEFFECT * call(classEFC_SYS_COMMON *, unsigned long);
extern "C" void efc_col_set(classEFC_COLOR *, classEFFECT *, unsigned int, unsigned int);

unsigned int Set_water_splash(classOBJ_MODEL * pObj, BODY_BURN_TBL * pTbl, unsigned char efc_no, unsigned int clothes)
{
    classEFC1C * pEfc;
    int i;

    if (!pObj || !pTbl)
        return 0;
    if ((pEfc = (classEFC1C *)call((classEFC_SYS_COMMON *)DAT_004e7490, ((unsigned long)0x800 << 32) | 0x1c0001)) != 0) {
        pEfc->mpObj = pObj;
        pEfc->mpTbl = pTbl;
        pEfc->mEfc_no = efc_no;
        pEfc->mClothes = clothes;
        pEfc->mStatus |= 1;
        efc_col_set((classEFC_COLOR *)DAT_00568f50, (classEFFECT *)pEfc, 2, 0);
        pEfc->m13 = 0;
        pEfc->m2c = 0;
        pEfc->m12 = 1;
        pEfc->m28 = -20;
        for (i = 0; pEfc->mpTbl[i].mJnt != -1; i++)
            ;
        pEfc->mTbl_num = i;
        pEfc->m91 = (i * 12 + 3) >> 1;
        return 1;
    }
    return 0;
}

#endif

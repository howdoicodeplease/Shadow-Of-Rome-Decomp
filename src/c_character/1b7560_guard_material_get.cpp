// Recovered from c_character.cpp: guard_material_get at 0x1b7560, 216 bytes.
// group3 clean C

#ifndef RECOVERED_GUARD_MATERIAL_GET_CPP
#define RECOVERED_GUARD_MATERIAL_GET_CPP

class classWEAPON {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char mKind;           // +0x2
};

struct MATERIAL_INFO {
    unsigned long mFlag;           // +0x0
    unsigned char _pad_8[32];
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x4c9];
    signed char mGuard_flag;       // +0x4c9
    unsigned char _pad_4ca[0x51c - 0x4ca];
    classWEAPON *mpWeapon[2];      // +0x51c
    unsigned long guard_material_get(int guard_flag);
};

extern MATERIAL_INFO DAT_00451fd8[];

unsigned long classCHARACTER::guard_material_get(int guard_flag)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    unsigned long result;

    pWep_rh = mpWeapon[0];
    pWep_lh = mpWeapon[1];
    result = 0;
    if (guard_flag == -1)
        guard_flag = mGuard_flag & 0xf;
    switch (guard_flag) {
    case 1:
        if (pWep_rh)
            result = DAT_00451fd8[pWep_rh->mKind].mFlag & 0x700000000;
        else
            result = 0x300000000;
        break;
    case 2:
        if (pWep_lh)
            result = DAT_00451fd8[pWep_lh->mKind].mFlag & 0x700000000;
        else
            result = 0x300000000;
        break;
    case 3:
        result = 0x300000000;
        break;
    }
    return result;
}

#endif

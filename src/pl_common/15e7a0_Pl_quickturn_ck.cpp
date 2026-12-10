// Recovered from pl_common.cpp: Pl_quickturn_ck at 0x15e7a0, 216 bytes.
// Pl_quickturn_ck matched (group2)

#ifndef RECOVERED_PL_QUICKTURN_CK_CPP
#define RECOVERED_PL_QUICKTURN_CK_CPP

// Pl_quickturn_ck at 0x15e7a0 (pl_common.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[0xb2];
    short mDir;                    // +0xb2
    unsigned char _pad_b4[0x4ca - 0xb4];
    signed char m4ca;              // +0x4ca
    unsigned char _pad_4cb[0x5d8 - 0x4cb];
    unsigned char m5d8;            // +0x5d8
    unsigned char _pad_5d9[0x6b0 - 0x5d9];
    float mStick_len;              // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mStick_dir;              // +0x6bc
    unsigned char _pad_6be[0x7ec - 0x6be];
    unsigned int mPad_on;          // +0x7ec
};

extern unsigned char DAT_0055140d;
extern short DAT_00523302;

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_quickturn_ck(classPLAYER * pPl)
{
    if ((DAT_0055140d >> 2) == 3) {
        return 0;
    }
    if (ABS(DAT_00523302) > 256) {
        return 0;
    }
    if (pPl->m5d8) {
        return 0;
    }
    if (!(pPl->mPad_on & 0x10000) && pPl->mStick_len > 2.0f && !pPl->m4ca
        && ((pPl->mDir - pPl->mStick_dir - 1792) & 0xfff) < 512) {
        return 1;
    }
    return 0;
}

#endif

// Recovered from pl03.cpp: pl03_move_die at 0x2ad370, 784 bytes.
// big10 clean C

#ifndef RECOVERED_PL03_MOVE_DIE_CPP
#define RECOVERED_PL03_MOVE_DIE_CPP

// pl03_move_die  0x2ad370  (784 bytes)
// from pl03.cpp.  Death of pl03 (the chariot rider): the fall motions, then
// once the fade is done the scene change request.

class classWEAPON;
class classAUDIENCE;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_BASE * mpMotion;           // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x382 - 0x272];
    short mLife;                           // +0x382
    unsigned char _pad_384[0x3a6 - 0x384];
    short m3a6;                            // +0x3a6
    unsigned char _pad_3a8[0x448 - 0x3a8];
    unsigned long mDamage_flag;            // +0x448
    unsigned char _pad_450[0x4c8 - 0x450];
    unsigned char m4c8;                    // +0x4c8
    unsigned char _pad_4c9;
    signed char mCarry_flag;               // +0x4ca
    unsigned char _pad_4cb[2];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x665 - 0x524];
    signed char m665;                      // +0x665
};

extern unsigned int DAT_005233a4;
extern int DAT_004ea16c;
extern unsigned int DAT_00552548;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;

extern "C" void se_call(unsigned int, classPLAYER *, float *, unsigned int, signed char, unsigned char);

static inline void pl_die_voice(classPLAYER *pPl)
{
    if (!(pPl->m3a6 & 0x8000)) {
        se_call(0x100050f, pPl, pPl->mPos, 0, 0, 0);
        pPl->m3a6 |= 0x8000;
    }
}

unsigned int pl03_move_die(classPLAYER *pPl)
{
    DAT_005233a4 = 0;
    switch (pPl->mRno2) {
    case 0:
        switch (pPl->mRno3) {
        case 0:
        case 1:
            if (pPl->mRno3 == 0)
                pPl->mpMotion->set(2598, 0x40040);
            else
                pPl->mpMotion->set(2599, 0x40040);
            pl_die_voice(pPl);
            pPl->mTimer0 = 120;
            pPl->mRno2++;
            break;
        case 2:
            if (pPl->m665 == 0)
                pPl->mpMotion->set(0xfff1e83, 0x40000);
            else
                pPl->mpMotion->set(0xfff1e86, 0x40000);
            pPl->m4c8 = 3;
            pPl->mTimer0 = 90;
            pPl->mRno2 += 3;
            break;
        }
        pPl->mMuteki_flag = -1;
        break;
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            if (pPl->mRno3 == 0)
                pPl->mpMotion->set(812, 0x40040);
            else
                pPl->mpMotion->set(813, 0x40040);
            pPl->mRno2++;
        }
        break;
    case 2:
        if (pPl->mpMotion->end_check(0)) {
            if (pPl->mRno3 == 0)
                pPl->mpMotion->set(814, 64);
            else
                pPl->mpMotion->set(815, 64);
            pPl->mRno2++;
        }
        break;
    case 3:
        if (DAT_00552548 & 0x20) {
            DAT_004ea16c |= 0x800;
            DAT_004be2f8 = 2;
            if (pPl->mLife >= 0)
                DAT_004be2f9 = 15;
            else
                DAT_004be2f9 = 0;
            DAT_004be2fa = 3;
        }
        break;
    }
    pPl->m30 |= 0x400000000UL;
    return 0;
}

#endif

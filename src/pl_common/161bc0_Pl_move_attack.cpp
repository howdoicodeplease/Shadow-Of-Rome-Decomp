// Recovered from pl_common.cpp: Pl_move_attack at 0x161bc0, 232 bytes.
// Pl_move_attack matched (group2)

#ifndef RECOVERED_PL_MOVE_ATTACK_CPP
#define RECOVERED_PL_MOVE_ATTACK_CPP

// Pl_move_attack at 0x161bc0 (pl_common.cpp).

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mWep_attr;       // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned long mStatus;         // +0x20
    unsigned char _pad_28[0x448 - 0x28];
    unsigned long mCondition;      // +0x448
    unsigned char _pad_450[0x520 - 0x450];
    classWEAPON * mpWep;           // +0x520
    unsigned char _pad_524[0x6c8 - 0x524];
    unsigned char m6c8;            // +0x6c8
    unsigned char _pad_6c9[0x7ec - 0x6c9];
    unsigned int mPad_on;          // +0x7ec
};

extern int DAT_005233a4;

static inline int attack_type_get(classPLAYER * pPl)
{
    classWEAPON * pWep = pPl->mpWep;

    if (pPl->mPad_on & 0x10000) {
        if (!(pPl->mCondition & 0xc0)) {
            return 1;
        }
        if (!(pPl->mPad_on & 0x400000) || (pWep && (pWep->mWep_attr & 0x0000800000000000))) {
            return 1;
        }
        return 2;
    }
    return 0;
}

unsigned int Pl_move_attack(classPLAYER * pPl)
{
    DAT_005233a4 = 2;
    switch (pPl->mRno2) {
    case 0:
        pPl->mRno2++;
    case 1:
        if (pPl->m6c8) {
            pPl->m6c8--;
        }
        break;
    }
    if (attack_type_get(pPl)) {
        pPl->mStatus |= 0x4000000;
    }
    return 0;
}

#endif

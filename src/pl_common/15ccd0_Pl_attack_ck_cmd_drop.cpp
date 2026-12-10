// Recovered from pl_common.cpp: Pl_attack_ck_cmd_drop at 0x15ccd0, 320 bytes.
// Pl_attack_ck_cmd_drop

#ifndef RECOVERED_PL_ATTACK_CK_CMD_DROP_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_DROP_CPP

// Pl_attack_ck_cmd_drop at 0x15ccd0 (320 bytes, pl_common.cpp).

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;       // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    unsigned char mRno1;       // +0x15
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[0x4ca - 0x18];
    signed char mCarry_flag;   // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    classWEAPON * mpWeapon_rh; // +0x51c
    classWEAPON * mpWeapon_lh; // +0x520
    unsigned char _pad_524[0x544 - 0x524];
    classWEAPON * mpWeapon_hd; // +0x544
    unsigned char _pad_548[0x7ec - 0x548];
    unsigned int mPad_on;      // +0x7ec
};

unsigned int Pl_attack_ck_cmd_drop(classPLAYER * pPl)
{
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;
    classWEAPON * pWep_hd;

    pWep_rh = pPl->mpWeapon_rh;
    pWep_lh = pPl->mpWeapon_lh;
    pWep_hd = pPl->mpWeapon_hd;
    if ((pPl->mPad_on & 0x2000000) && pWep_rh && (pWep_rh->mAttr & 0x100000000UL)) {
        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2a00;
        return 1;
    }
    if (pPl->mPad_on & 0x4000000) {
        if (pWep_rh && (pWep_rh->mAttr & 2) && (pWep_rh->mAttr & 0x100000000UL)) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2a00;
            return 1;
        }
        if (pWep_lh && (pWep_lh->mAttr & 0x100000000UL)) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1002a00;
            return 2;
        }
    }
    if ((pPl->mPad_on & 0x8000000) && pWep_hd && (pWep_hd->mAttr & 0x100000000UL) && !pPl->mCarry_flag) {
        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0xa002a00;
        return 3;
    }
    return 0;
}

#endif

// Recovered from pl_common.cpp: Pl_attack_ck_cmd_appeal at 0x15ce10, 212 bytes.
// Pl_attack_ck_cmd_appeal matched (group2)

#ifndef RECOVERED_PL_ATTACK_CK_CMD_APPEAL_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_APPEAL_CPP

// Pl_attack_ck_cmd_appeal at 0x15ce10 (pl_common.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;           // +0x15
    unsigned char _pad_16[0x28 - 0x16];
    unsigned long mStatus;         // +0x28
    unsigned char _pad_30[0x4d0 - 0x30];
    signed char m4d0;              // +0x4d0
    unsigned char _pad_4d1[0x6c4 - 0x4d1];
    unsigned char m6c4;            // +0x6c4
    unsigned char _pad_6c5[0x6cc - 0x6c5];
    int m6cc;                      // +0x6cc
    unsigned char _pad_6d0[0x7ec - 0x6d0];
    unsigned int mPad_on;          // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int mPad_trg;         // +0x7f4
};

extern "C" void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);

unsigned int Pl_attack_ck_cmd_appeal(classPLAYER * pPl, int mode)
{
    unsigned int pad;

    if (pPl->m4d0) {
        return 0;
    }
    if (pPl->mRno1 == 67) {
        return 0;
    }
    if (pPl->mStatus & 0x0020000000200000) {
        return 0;
    }
    if (pPl->m6cc && pPl->m6c4 == 5) {
        return 0;
    }
    pad = mode ? pPl->mPad_on : pPl->mPad_trg;
    if ((pad & 0x60000) == 0x60000) {
        Pl_attack_param_set(pPl, 9, 3089);
        return 1;
    }
    return 0;
}

#endif

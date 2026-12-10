// Recovered from pl03.cpp: Pl03_attack_ck at 0x2ad140, 180 bytes.
// Pl03_attack_ck: switch(type) single case gives the beqz+b shape

#ifndef RECOVERED_PL03_ATTACK_CK_CPP
#define RECOVERED_PL03_ATTACK_CK_CPP

class classWEAPON {
public:
    char pad0[1256];
    unsigned long mFlag;
};

class classPLAYER {
public:
    char pad0[1300];
    void *mpWep_lh;
    int pad518;
    classWEAPON *mpWep_rh;
    char pad520[1732 - 1312];
    unsigned char mAttack_no;
    char pad6c5[1740 - 1733];
    unsigned int mCmd;
    char pad6d0[2036 - 1744];
    unsigned int mStatus;
};

void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);

unsigned int Pl03_attack_ck(classPLAYER *pPl, unsigned int type)
{
    classWEAPON *pWep_rh = pPl->mpWep_rh;

    if (pPl->mpWep_lh == 0)
        return 0;
    switch (type) {
    case 0:
        if (pPl->mCmd & 0xc) {
            Pl_attack_param_set(pPl, pPl->mAttack_no, (pPl->mCmd & ~0xc) | ((pPl->mCmd & 0xc) >> 2));
            return 1;
        }
        if ((pPl->mStatus & 0x200000) && pWep_rh && (pWep_rh->mFlag & 0x1000000)) {
            Pl_attack_param_set(pPl, 0, 1);
            return 1;
        }
        break;
    }
    return 0;
}

#endif

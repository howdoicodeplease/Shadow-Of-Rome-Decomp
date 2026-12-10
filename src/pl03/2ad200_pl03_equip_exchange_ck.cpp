// Recovered from pl03.cpp: pl03_equip_exchange_ck at 0x2ad200, 364 bytes.
// pl03_equip_exchange_ck: RAND_STEP tested inline, equip SE

#ifndef RECOVERED_PL03_EQUIP_EXCHANGE_CK_CPP
#define RECOVERED_PL03_EQUIP_EXCHANGE_CK_CPP

class classWEAPON {
public:
    char pad0[900];
    void *m384;
    char pad388[0x397 - 0x388];
    signed char mType;
};

struct CARRY_FREE {
    char pad0[0x1c];
    classWEAPON *pWep;
};

class classCTRL {
public:
    char pad0[0x3a4];
    CARRY_FREE *mpFree;
};

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long mFlag;
    char pad28[0x90 - 0x28];
    float mPos[4];
    char pada0[0x38c - 0xa0];
    classCTRL *mpCtrl;
};

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

extern unsigned int DAT_004ec270;
extern unsigned int DAT_004b1d64 __attribute__((section(".sdata")));

unsigned int pl03_equip_exchange_ck(classPLAYER *pPl)
{
    classWEAPON *pWep;

    if (pPl->mpCtrl == 0)
        return 0;
    if (pPl->mFlag & 0x20000000000000UL)
        return 0;
    pWep = pPl->mpCtrl->mpFree->pWep;
    if (pWep) {
        if ((DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u) & 1)
            se_call(0x2bf4090d, (unsigned int)pPl, 0, 0, 0, 0);
        else
            se_call(0x2cf4090d, (unsigned int)pPl, 0, 0, 0, 0);
        se_call(0x2df4090d, (unsigned int)pPl, pPl->mPos, 0, 0, 0);
        if (pWep->m384)
            DAT_004b1d64 |= 2;
        else
            DAT_004b1d64 |= 4;
        if (pWep->mType == 0)
            return 1;
        if (pWep->mType == 2)
            return 2;
    }
    return 0;
}

#endif

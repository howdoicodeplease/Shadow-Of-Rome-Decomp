// Recovered from c_hit_man.cpp: set_param at 0x1721b0, 520 bytes.
// big10 clean C

// Recovered from c_hit_man.cpp: classHIT_MAN::set_param at 0x1721b0.
// Accumulates one hit from the sender work into the receiver work: damage
// and stun sums saturate at 0xffff, the strongest power and level are kept,
// flags are merged, and the attacking weapon (or its owner) is recorded.

#ifndef RECOVERED_SET_PARAM_CPP
#define RECOVERED_SET_PARAM_CPP

#include "include/vu0.h"

struct OWNER_W {
    unsigned char _pad_0;
    unsigned char mKind;            // +0x1
};

struct WEP_W {
    unsigned char _pad_0;
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[0x384 - 2];
    OWNER_W *pOwner;                // +0x384
    OWNER_W *pOwner2;               // +0x388
    unsigned char _pad_38c[0x4e8 - 0x38c];
    unsigned long mAttr;            // +0x4e8
};

struct HIT_WORK {
    unsigned char _pad_0[4];
    WEP_W *pParent;                 // +0x04
    unsigned char _pad_8[0x64 - 8];
    unsigned short m64;             // +0x64
    unsigned short m66;             // +0x66
    unsigned short m68;             // +0x68
    unsigned short m6a;             // +0x6a
    unsigned short m6c;             // +0x6c
    unsigned short m6e;             // +0x6e
    unsigned long m70;              // +0x70
    unsigned long m78;              // +0x78
    unsigned char m80;              // +0x80
    unsigned char m81;              // +0x81
    short m82;                      // +0x82
    short m84;                      // +0x84
    unsigned char m86;              // +0x86
    unsigned char m87;              // +0x87
    WEP_W *m88;                     // +0x88
    short m8c;                      // +0x8c
    short m8e;                      // +0x8e
    unsigned char _pad_90[0xa0 - 0x90];
    WEP_W *ma0;                     // +0xa0
    WEP_W *ma4;                     // +0xa4
    short ma8;                      // +0xa8
    short maa;                      // +0xaa
    unsigned char _pad_ac[0xb0 - 0xac];
    unsigned long mb0;              // +0xb0
    unsigned long mb8;              // +0xb8
};

class classHIT_MAN {
public:
    void set_param(HIT_WORK *pRec, HIT_WORK *pSend);
};

void classHIT_MAN::set_param(HIT_WORK *pRec, HIT_WORK *pSend)
{
    unsigned int result;
    WEP_W *pWep;

    pRec->m66 = pSend->m64;
    result = pSend->m68 + pRec->m6a;
    if (result >= 0x10000) {
        result = 0xffff;
    }
    pRec->m6a = result;
    if (pRec->m6e <= pSend->m6c) {
        pRec->m6e = pSend->m6c;
    }
    pRec->m78 |= pSend->m70 | 0x8000000000000000;
    if (!(pSend->m70 & 0x4000000000000000)) {
        pRec->m78 &= ~0x4000000000000000;
    }
    pRec->mb8 |= pSend->mb0;
    if (pSend->m80 < 10) {
        pRec->m81 = pSend->m80;
    }
    pRec->m88 = pSend->pParent;
    pWep = pSend->pParent;
    switch (pWep->mKind) {
    case 0:
        pRec->ma0 = pWep;
        break;
    case 4:
        if (pWep) {
            if (pWep->pOwner) {
                if (!(pWep->mAttr & 0x800000000000) || (pSend->m70 & 0x4000)) {
                    if (pWep->pOwner->mKind == 0) {
                        pRec->ma0 = pWep;
                    }
                }
            }
            if (pWep->pOwner2 && pWep->pOwner2->mKind == 0) {
                pRec->ma4 = pSend->pParent;
            }
        }
        break;
    }
    result = pSend->m82 + pRec->m84;
    if (result >= 0x10000) {
        result = 0xffff;
    }
    pRec->m84 = result;
    if (pRec->m87 < pSend->m86) {
        pRec->m87 = pSend->m86;
    }
    result = pSend->m8c + pRec->m8e;
    if (result >= 0x10000) {
        result = 0xffff;
    }
    pRec->m8e = result;
    result = pSend->ma8 + pRec->maa;
    if (result >= 0x10000) {
        result = 0xffff;
    }
    pRec->maa = result;
}

#endif

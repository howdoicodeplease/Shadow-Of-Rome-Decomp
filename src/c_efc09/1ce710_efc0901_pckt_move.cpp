// Recovered from c_efc09.cpp: efc0901_pckt_move at 0x1ce710, 336 bytes.
// limit compared on the left; shared inline packet step

#ifndef RECOVERED_EFC0901_PCKT_MOVE_CPP
#define RECOVERED_EFC0901_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;  // +0x2
    unsigned char m3;  // +0x3
};

// Shared pseudo-random seed at 0x4ec270, stepped in place. It must be one
// assignment expression: separate statements put the xor result in
// a different register.
inline unsigned int pckt_move(unsigned char * base)
{
    EFC_PCKT_POLYGON * pPckt;

    if (--*(unsigned char *)(base + 0x11) == 0) {
        *(unsigned int *)(base + 0x14) += 4;
        pPckt = (EFC_PCKT_POLYGON *)*(unsigned int *)(base + 0x14);
        if (pPckt->m2 == 0) {
            return 0;
        }
        if (pPckt->m3 & 0x10) {
            *(unsigned int *)(base + 0x14) =
                (unsigned int)((unsigned char *)pPckt - (pPckt->m2 << 2));
            *(unsigned char *)(base + 0x11) =
                ((EFC_PCKT_POLYGON *)*(unsigned int *)(base + 0x14))->m2;
        } else {
            *(unsigned char *)(base + 0x11) = pPckt->m2;
        }
    }
    return 1;
}

struct EFC0901_PCKT_FREE {
    unsigned char mMode; // +0x0
    unsigned char _pad_1;
    unsigned short mAlpha; // +0x2
    unsigned short mSub; // +0x4
};

unsigned int efc0901_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;
    EFC0901_PCKT_FREE * pPf = (EFC0901_PCKT_FREE *)(base + 8);

    *(unsigned short *)(base + 0x1c) += 3;
    *(unsigned short *)(base + 0x1e) += *(signed char *)(base + 0x07);

    if (pPf->mMode == 0) {
        if (*(unsigned int *)0x700002e0 <= pPf->mAlpha + *(unsigned int *)0x700002e4) {
            pPf->mAlpha = *(unsigned int *)0x700002e0;
            pPf->mMode = 1;
        } else {
            pPf->mAlpha += *(unsigned int *)0x700002e4;
        }
    } else {
        if (pPf->mAlpha <= pPf->mSub) {
            return 0;
        }
        pPf->mAlpha -= pPf->mSub;
    }
    *(unsigned char *)(base + 0x1b) = pPf->mAlpha >> 8;

    if (!pckt_move(base)) {
        return 0;
    }
    Vu0AddVector((float *)(base + 0x20), (float *)(base + 0x30), (float *)(base + 0x20));
    return 1;
}

#endif

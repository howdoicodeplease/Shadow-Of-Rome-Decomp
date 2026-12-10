// Recovered from c_efc0f.cpp: efc0f01_pckt_toach_move at 0x1d1370, 296 bytes.
// pckt toach move; PRNG macro, inline pckt_move

// efc0f01_pckt_toach_move at 0x1d1370, 296 bytes.

#ifndef RECOVERED_EFC0F01_PCKT_TOACH_MOVE_CPP
#define RECOVERED_EFC0F01_PCKT_TOACH_MOVE_CPP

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
#define RAND_STEP() ((*(unsigned int *)0x4ec270) = \
    (((*(unsigned int *)0x4ec270) << 1) + ((*(unsigned int *)0x4ec270) >> 31) + 1) ^ 0x873ca9e5u)

// The shared packet animation step: advances to the next polygon when the
// frame counter runs out and loops back on the loop flag. 0 at the end.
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

unsigned int efc0f01_pckt_toach_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;

    *(unsigned int *)(base + 0x1c) = ((RAND_STEP() & 0xfff) << 16) |
        ((*(unsigned int *)0x700002e0 * (*(unsigned int *)0x700002e8 + 0x70)) >> 7);

    *(unsigned int *)0x700002e8 = (*(unsigned int *)0x700002e8 + 4) & 0x1f;

    sceVu0CopyVector((float *)(base + 0x20), (const float *)0x70000000);
    *(unsigned int *)(base + 0x18) = *(unsigned int *)0x700002e4;

    if (!pckt_move(base)) {
        return 0;
    }
    return 1;
}

#endif

// Recovered from c_efc1b.cpp: efc1b00_pckt_move at 0x31f0f0, 272 bytes.
// uses the shared inline packet step

#ifndef RECOVERED_EFC1B00_PCKT_MOVE_CPP
#define RECOVERED_EFC1B00_PCKT_MOVE_CPP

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

unsigned int efc1b00_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;

    switch (*(int *)(base + 0x08)) {
    case 0:
        if (*(unsigned char *)(base + 0x1b) <= *(unsigned char *)(base + 0x07)) {
            return 0;
        }
        *(unsigned char *)(base + 0x1b) -= *(unsigned char *)(base + 0x07);
        if (!pckt_move(base)) {
            return 0;
        }
        Vu0AddVector((float *)(base + 0x20), (float *)(base + 0x30), (float *)(base + 0x20));
        *(float *)(base + 0x34) -= 0.15f;
        break;
    case 1:
        break;
    }
    return 1;
}

#endif

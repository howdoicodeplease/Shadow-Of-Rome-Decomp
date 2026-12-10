// Recovered from c_efc1d.cpp: efc1d00_pckt_move at 0x330e90, 280 bytes.
// efc1d00 pckt move; inline pckt_move

// efc1d00_pckt_move at 0x330e90, 280 bytes.

#ifndef RECOVERED_EFC1D00_PCKT_MOVE_CPP
#define RECOVERED_EFC1D00_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;  // +0x2
    unsigned char m3;  // +0x3
};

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

unsigned int efc1d00_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;

    Vu0AddVector((float *)(base + 0x20), (float *)(base + 0x30), (float *)(base + 0x20));
    *(float *)(base + 0x34) -= 0.8f;

    *(unsigned short *)(base + 0x1e) +=
        (unsigned short)*(unsigned int *)(base + 0x08);

    if (*(unsigned int *)(base + 0x0c) != 0) {
        (*(unsigned int *)(base + 0x0c))--;
    } else {
        if (*(unsigned char *)(base + 0x1b) < 9) {
            return 0;
        }
        *(unsigned char *)(base + 0x1b) -= 8;
    }

    if (!pckt_move(base)) {
        return 0;
    }
    return 1;
}

#endif

// Recovered from c_efc1c.cpp: efc1c00_pckt_move at 0x32fdf0, 264 bytes.
// efc1c00 pckt move; inline pckt_move

// efc1c00_pckt_move at 0x32fdf0, 264 bytes.

#ifndef RECOVERED_EFC1C00_PCKT_MOVE_CPP
#define RECOVERED_EFC1C00_PCKT_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;  // +0x2
    unsigned char m3;  // +0x3
};

struct EFC1C00_PCKT_FREE {
    unsigned short m00; // +0x00
    unsigned short m02; // +0x02
    unsigned short m04; // +0x04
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

unsigned int efc1c00_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;
    EFC1C00_PCKT_FREE * pPf = (EFC1C00_PCKT_FREE *)(base + 8);

    *(unsigned short *)(base + 0x1c) += *(unsigned short *)(base + 0x08);

    if (*(unsigned short *)(base + 0x0a) <= *(unsigned short *)(base + 0x0c)) {
        return 0;
    }

    pPf->m02 = (unsigned short)(*(unsigned short *)(base + 0x0a) -
                                *(unsigned short *)(base + 0x0c));
    *(unsigned char *)(base + 0x1b) = (unsigned char)(pPf->m02 >> 8);

    if (!pckt_move(base)) {
        return 0;
    }

    Vu0AddVector((float *)(base + 0x20), (float *)(base + 0x30), (float *)(base + 0x20));
    *(float *)(base + 0x34) -= 0.8f;

    return 1;
}

#endif

// Recovered from c_efc18.cpp: efc1804_pckt_move at 0x2f4660, 224 bytes.

#ifndef RECOVERED_EFC1804_PCKT_MOVE_CPP
#define RECOVERED_EFC1804_PCKT_MOVE_CPP

// Sibling clone of efc1c00_pckt_move (0x32fdf0) onto efc1804_pckt_move (0x2f4660) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// efc1804_pckt_move at 0x2f4660, 224 bytes (template from c_efc1c.cpp 0x32fdf0).
// efc1c00 pckt move; inline pckt_move

//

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

unsigned int efc1804_pckt_move(EFC_PCKT_HEAD * pHead)
{
    unsigned char * base = (unsigned char *)pHead;

    *(unsigned short *)(base + 0x1c) +=
        (unsigned short)(*(unsigned short *)(*(unsigned int *)0x700002e4 + 0x1c) << 2);

    if (*(unsigned int *)(base + 0x08) <= 0x400) {
        return 0;
    }
    *(unsigned int *)(base + 0x08) -= 0x400;
    *(unsigned char *)(base + 0x1b) = *(unsigned int *)(base + 0x08) >> 8;

    if (!pckt_move(base)) {
        return 0;
    }
    return 1;
}

#endif

#endif

// Recovered from c_efc10.cpp: efc1000_pckt_fog_move at 0x276d60, 776 bytes.
// DeepSeek rewrite: wrap as a macro, f = p->m20 = WRAP512(p->m20); if (f < 0) p->m20 += 512.0f

#ifndef RECOVERED_EFC1000_PCKT_FOG_MOVE_CPP
#define RECOVERED_EFC1000_PCKT_FOG_MOVE_CPP

// efc1000_pckt_fog_move (0x276d60): scrolls a fog polygon's texture offset
// by the camera motion (scratchpad), wraps it, and steps the packet.

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[2];
    unsigned char m2;
    unsigned char m3;
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[0x11];
    unsigned char m11;
    unsigned char _pad_12[2];
    EFC_PCKT_POLYGON *m14;
    unsigned char _pad_18[8];
    float m20;
    float m24;
    float m28;
    unsigned char _pad_2c[4];
    float m30;
    float m34;
    unsigned char _pad_38[4];
    float m3c;
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_DIR ((float *)0x70000010)
#define SPR_OFS ((int *)0x70000100)

inline unsigned int pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_POLYGON *pPckt;

    if (--pHead->m11 == 0) {
        pHead->m14 = (EFC_PCKT_POLYGON *)((unsigned int)pHead->m14 + 4);
        pPckt = pHead->m14;
        if (pPckt->m2 == 0) {
            return 0;
        }
        if (pPckt->m3 & 0x10) {
            pHead->m14 = (EFC_PCKT_POLYGON *)((unsigned char *)pPckt - (pPckt->m2 << 2));
            pHead->m11 = pHead->m14->m2;
        } else {
            pHead->m11 = pPckt->m2;
        }
    }
    return 1;
}

#define WRAP512(x) ((x) - (float)((int)((x) / 512.0f) << 9))


unsigned int efc1000_pckt_fog_move(EFC_PCKT_HEAD * pHead)
{
    int tmp1;
    float f;

    pHead->m20 += (pHead->m30 + SPR_DIR[0]) / pHead->m3c;
    pHead->m24 += (pHead->m34 + SPR_DIR[1]) / pHead->m3c;
    pHead->m28 -= SPR_DIR[2] / 800.0f;
    pHead->m20 += (float)SPR_OFS[1];
    pHead->m24 += (float)SPR_OFS[0];
    tmp1 = (int)pHead->m28;
    f = pHead->m28 - (float)tmp1;
    pHead->m28 = f;
    if (f < 0.0f) {
        pHead->m28 += 1.0f;
        tmp1 = 1;
    }
    if (tmp1) {
        pHead->m20 = (float)((RAND_STEP() & 0xffff) << 9) / 65536.0f;
        pHead->m24 = (float)((RAND_STEP() & 0xffff) << 9) / 65536.0f;
    } else {
        f = pHead->m20 = WRAP512(pHead->m20);
        if (f < 0.0f)
            pHead->m20 += 512.0f;
        f = pHead->m24 = WRAP512(pHead->m24);
        if (f < 0.0f)
            pHead->m24 += 512.0f;
    }
    if (!pckt_move(pHead)) {
        return 0;
    }
    return 1;
}

#endif

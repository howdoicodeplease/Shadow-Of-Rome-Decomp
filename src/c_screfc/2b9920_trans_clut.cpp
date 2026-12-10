// Recovered from c_screfc.cpp: trans_clut at 0x2b9920, 1508 bytes.
// Sends a 256-entry CLUT to GS address adr: BITBLTBUF/TRXPOS/TRXREG/TRXDIR through A+D, then 64 quadwords in IMAGE mode with the CSM1 block swizzle, then TEXFLUSH. pkt_open/pkt_ad are the inline GIF packet helpers on the +0x7820 packet state.

#ifndef RECOVERED_TRANS_CLUT_CPP
#define RECOVERED_TRANS_CLUT_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned int pad34[2];
    unsigned char *pCur;        // +0x783c
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void trans_clut(unsigned int adr, unsigned int *clut);
};

inline void classSCREFC::pkt_open(unsigned int flg, unsigned int nreg, u_long regs)
{
    unsigned int qwc;
    unsigned int nloop;
    unsigned char *p;

    if (pkt.flg == flg && pkt.nreg == nreg && pkt.regs == regs) {
        return;
    }
    if (pkt.regs) {
        qwc = (int)(pkt.pCur - (unsigned char *)pkt.pTag) / 16 - 1;
        if (pkt.flg == 1) {
            qwc *= 2;
        }
        if (pkt.nreg) {
            nloop = qwc / pkt.nreg;
        } else {
            nloop = qwc / 16;
        }
        if (pkt.flg == 2) {
            nloop = qwc;
        }
        pkt.pTag[0] = ((u_long)pkt.flg << 58) | (u_long)nloop | ((u_long)pkt.nreg << 60);
        pkt.pTag[1] = pkt.regs;
        pkt.flg = 0;
        pkt.nreg = 0;
        pkt.regs = 0;
    }
    p = pkt.pCur;
    pkt.pCur = p + 16;
    pkt.pTag = (u_long *)p;
    pkt.flg = flg;
    pkt.nreg = nreg;
    pkt.regs = regs;
}

inline void classSCREFC::pkt_ad(u_long data, u_long reg)
{
    ((u_long *)pkt.pCur)[0] = data;
    ((u_long *)pkt.pCur)[1] = reg;
    pkt.pCur += 16;
}

void classSCREFC::trans_clut(unsigned int adr, unsigned int *clut)
{
    u_long128 *clut128;
    unsigned int i;
    unsigned int n;

    pkt_open(0, 1, 0xe);
    pkt_ad(((u_long)adr << 32) | ((u_long)4 << 48), 0x50);
    pkt_ad(0, 0x51);
    pkt_ad(16 | ((u_long)16 << 32), 0x52);
    pkt_ad(0, 0x53);
    pkt_open(2, 1, 1);
    clut128 = (u_long128 *)clut;
    for (i = 0; i < 64; i++) {
        n = (i ^ (i >> 1)) & 2;
        *(u_long128 *)pkt.pCur = clut128[i ^ (n | (n << 1))];
        pkt.pCur += 16;
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 0x3f);
}

#endif

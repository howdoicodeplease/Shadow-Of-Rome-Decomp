// Recovered from c_screfc.cpp: begin_effect at 0x2e5310, 324 bytes.
// big10 clean C

// Recovered from c_screfc.cpp: classSCREFC::begin_effect at 0x2e5310, 324 bytes.
// Opens an A+D GIF packet (closing any open one) and writes the first
// register: TEXFLUSH-style 0x19 with 0x0000790000007000.

#ifndef RECOVERED_BEGIN_EFFECT_CPP
#define RECOVERED_BEGIN_EFFECT_CPP

typedef unsigned long u_long;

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
    void begin_effect();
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
        nloop = pkt.nreg ? qwc / pkt.nreg : qwc / 16;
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

void classSCREFC::begin_effect()
{
    pkt_open(0, 1, 14);
    pkt_ad((u_long)0x7900 << 32 | 0x7000, 0x19);
}

#endif

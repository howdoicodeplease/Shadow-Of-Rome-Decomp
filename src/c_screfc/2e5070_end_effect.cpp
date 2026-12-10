// Recovered from c_screfc.cpp: end_effect at 0x2e5070, 660 bytes.
// big10 clean C

// Recovered from c_screfc.cpp: classSCREFC::end_effect at 0x2e5070, 660 bytes.
// Opens an A+D GIF packet (closing any open one) and restores the context-2
// GS state from the system environment (TEST, ZBUF, ALPHA, FRAME, SCISSOR...).

#ifndef RECOVERED_END_EFFECT_CPP
#define RECOVERED_END_EFFECT_CPP

typedef unsigned long u_long;

struct SYSTEM_GS_ENV {
    unsigned char _pad_0[0x20];
    u_long frame1;              // +0x20
    unsigned char _pad_28[0x40 - 0x28];
    u_long m40;                 // +0x40
};

extern SYSTEM_GS_ENV *DAT_004ec27c;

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
    void end_effect();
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

void classSCREFC::end_effect()
{
    pkt_open(0, 1, 14);
    pkt_ad(DAT_004ec27c->m40, 0x19);
    pkt_ad(0, 9);
    pkt_ad(0x310000b0, 0x4f);
    pkt_ad(0x5020b, 0x48);
    pkt_ad(0, 0x4b);
    pkt_ad(DAT_004ec27c->frame1, 0x4d);
    pkt_ad((u_long)0x1ff << 16 | (u_long)0xdf << 48, 0x41);
    pkt_ad(1, 0x46);
    pkt_ad(0x61, 0x15);
}

#endif

// Recovered from c_screfc.cpp: rb_to_alpha at 0x2bcdb0, 808 bytes.
// big10 clean C

// classSCREFC::rb_to_alpha at 0x2bcdb0, 808 bytes.

#ifndef RECOVERED_RB_TO_ALPHA_CPP
#define RECOVERED_RB_TO_ALPHA_CPP

// Draws a 16x8 grid of 8x2-pixel sprites (UV, XYZ2 pairs in a packed reg
// list) that copies the red/blue channels into alpha; odd rows sample 4
// texels to the right.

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
    void rb_to_alpha();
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

#define RB_UV(u, v) ((u_long)(((u) << 4) + 8) | ((u_long)(((v) << 4) + 8) << 16))
#define RB_XY(x, y) ((u_long)((x) << 4) | ((u_long)((y) << 4) << 16))

void classSCREFC::rb_to_alpha()
{
    unsigned int y;
    unsigned int x;

    pkt_open(1, 4, 0x53d3);
    for (y = 0; y < 16; y++) {
        for (x = 0; x < 8; x++) {
            if (y & 1) {
                pkt_ad(RB_UV(x * 16 + 4, y * 4), RB_XY(x * 8 + 1792, y * 2 + 1936));
                pkt_ad(RB_UV(x * 16 + 12, y * 4 + 2), RB_XY(x * 8 + 1800, y * 2 + 1938));
            } else {
                pkt_ad(RB_UV(x * 16, y * 4), RB_XY(x * 8 + 1792, y * 2 + 1936));
                pkt_ad(RB_UV(x * 16 + 8, y * 4 + 2), RB_XY(x * 8 + 1800, y * 2 + 1938));
            }
        }
    }
}

#endif

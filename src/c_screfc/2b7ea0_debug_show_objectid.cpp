// Recovered from c_screfc.cpp: debug_show_objectid at 0x2b7ea0, 2324 bytes.

// Recovered from c_screfc.cpp: debug_show_objectid at 0x2b7ea0, 2324 bytes.
// classSCREFC::debug_show_objectid: builds a false-colour CLUT for object ids
// and draws the given buffer through it in 64-pixel columns.

#ifndef RECOVERED_DEBUG_SHOW_OBJECTID_CPP
#define RECOVERED_DEBUG_SHOW_OBJECTID_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned int pad34[2];
    unsigned char *pCur;        // +0x783c
    unsigned int pad7840;
    unsigned char mZa_flag;     // +0x7844
    unsigned char pad7845[0x78c0 - 0x7845];
    unsigned int mY;            // +0x78c0
    unsigned int mH;            // +0x78c4
    unsigned int mW;            // +0x78c8
    unsigned int pad78cc;
    unsigned int mClut_adr;     // +0x78d0
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    unsigned int calc_2n(int v);
    void trans_clut(unsigned int adr, unsigned int *clut);
    void debug_show_objectid(unsigned int fbp, unsigned int w, unsigned int h);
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

#define TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cld) (((u_long)(tbw) << 14) | (u_long)(tbp) | ((u_long)(psm) << 20) | ((u_long)(tw) << 26) | ((u_long)(th) << 30) | ((u_long)(tcc) << 34) | ((u_long)(tfx) << 35) | ((u_long)(cbp) << 37) | ((u_long)(cld) << 61))
#define HI_LO128(a, b, c) ((u_long128)((a) << 16 | ((u_long)(c) << 32)))
#define XYZ(x, y, z) ((u_long128)(((x) << 4) | (((y) << 4) << 16) | ((u_long)(z) << 32)))

void classSCREFC::debug_show_objectid(unsigned int fbp, unsigned int w, unsigned int h)
{
    unsigned int clut[256];
    unsigned int j;

    pkt_open(0, 1, 14);
    for (unsigned int i = 0; i <= 128; i++) {
        clut[i] = i + (i << 8) + (i << 16) + 0xff000000;
    }
    clut[248] = 0xff00ff00;
    clut[249] = 0xff20ff20;
    clut[250] = 0xff40ff40;
    clut[251] = 0xff60ff60;
    clut[252] = 0xff80ff80;
    clut[253] = 0xffa0ffa0;
    clut[254] = 0xffc0ffc0;
    clut[255] = 0xffe0ffe0;
    for (unsigned int i = 60; i <= 118; i++) {
        clut[i | 0x80] = 0xff0000ff + ((i - 60) << 9) + ((i - 60) << 17);
    }
    for (unsigned int i = 1; i <= 59; i++) {
        clut[i | 0x80] = (((i - 1) * 2) << 8) + ((i - 1) * 2) + 0xffff0000;
    }
    trans_clut(pkt.mClut_adr, clut);
    pkt_ad(TEX0(fbp << 5, w >> 6, 0x1b, calc_2n(w), calc_2n(h), 1, 1, pkt.mClut_adr, 1), 7);
    pkt_ad(HI_LO128(0x8, 0, 0xff000000), 77);
    pkt_ad(0x30000, 72);
    pkt_ad(790, 0);
    pkt_ad(0, 9);
    for (j = 0; j < (pkt.mW >> 6); j++) {
        pkt_ad((u_long)(j * 64) | ((u_long)(j * 64 + 63) << 16) | ((u_long)pkt.mY << 32) | ((u_long)(pkt.mH - 1) << 48), 65);
        pkt_ad(0x80008, 3);
        pkt_ad(XYZ(1792, 1936, -1), 13);
        pkt_ad((u_long)((w << 4) + 9) | ((u_long)((h << 4) + 9) << 16), 3);
        pkt_ad(XYZ(2304, 2160, 0), 5);
    }
}

#endif

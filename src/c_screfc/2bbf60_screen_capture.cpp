// Recovered from c_screfc.cpp: screen_capture at 0x2bbf60, 3656 bytes.
// big10 clean C

#ifndef RECOVERED_SCREEN_CAPTURE_CPP
#define RECOVERED_SCREEN_CAPTURE_CPP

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

struct SCREFC_ENV {
    unsigned int za_level;      // +0x78b4
    unsigned int debug_disp;
    unsigned int debug_mode;
    unsigned int scissor_t;     // +0x78c0
    unsigned int scissor_b;     // +0x78c4
    unsigned int scissor_r;     // +0x78c8
    unsigned int scissor_l;     // +0x78cc
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820
    unsigned char pad7840[0x78b4 - 0x7840];
    SCREFC_ENV mEnv;            // +0x78b4
    unsigned int mClut_adr;     // +0x78d0

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void rgb_to_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int mode);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void screen_capture();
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

#define SCIS ((u_long)(mEnv.scissor_b - 1) << 34 | ((u_long)mEnv.scissor_t << 24 | ((u_long)mEnv.scissor_l << 4 | 0xa | (u_long)(mEnv.scissor_r - 1) << 14)))

inline void classSCREFC::pkt_ad(u_long data, u_long reg)
{
    ((u_long *)pkt.pCur)[0] = data;
    ((u_long *)pkt.pCur)[1] = reg;
    pkt.pCur += 16;
}

void classSCREFC::screen_capture()
{
    unsigned int ofs;
    unsigned int j;
    unsigned int clut[256];
    unsigned int i;

    ofs = (1 << calc_2n(256)) * (1 << calc_2n(112)) / 2048;
    pkt_open(0, 1, 0xe);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad(0x310000b0 | 1UL << 32, 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad(SCIS, 9);
    pkt_ad(790, 0);
    for (j = 0; j < 8; j++) {
        pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x6fUL << 48, 65);
        pkt_ad(0, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0xe002000, 3);
        pkt_ad(0xffffffff80008000UL, 5);
    }
    for (i = 0; i < 256; i++) {
        clut[i] = i + (i << 8) + (i << 16) + (i << 24);
    }
    trans_clut(mClut_adr, clut);
    pkt_open(0, 1, 0xe);
    pkt_ad(0x31000000 | 1UL << 32, 79);
    pkt_ad(0x30000, 72);
    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x210f00 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x2040088, 77);
    pkt_ad(0x3fc005 | (1788UL << 32), 9);
    pkt_ad(790, 0);
    {
    unsigned int j;
    for (j = 0; j < 8; j++) {
        pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0xffUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007080UL, 13);
        pkt_ad(0x1c091009, 3);
        pkt_ad(0xffffffff95008080UL, 5);
    }
    }
    pkt_ad(0, 63);
    pkt_ad(0x40038 | 0xffffffUL << 32, 77);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x11100 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 21);
    pkt_ad(790, 0);
    pkt_ad(0, 9);
    {
    unsigned int j;
    for (j = 0; j < 4; j++) {
        pkt_ad((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16 | 0x6fUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0x79007000, 13);
        pkt_ad(0x7091009, 3);
        pkt_ad(0x80008000UL, 5);
    }
    }
    rgb_to_alpha(ofs + 56, 120, 1 << calc_2n(256), 1 << calc_2n(112), 0);
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
    rgb_to_alpha(ofs * 2 + 56, 120, 1 << calc_2n(256), 1 << calc_2n(112), 2);
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
}

#endif

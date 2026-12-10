// Recovered from c_screfc.cpp: screfc_edge_detect at 0x2cb400, 9552 bytes.

// Recovered from c_screfc.cpp: screfc_edge_detect at 0x2cb400, 9552 bytes.
// Edge-detect screen effect. type 0 builds an object-id alpha CLUT and draws
// 32-pixel strips through it; type 1 runs four CLUT passes (R/G/B channel
// shifts, then a flat 0x808080 ramp) with the thick_h/thick_v offsets.
// pkt_open/pkt_ad are the inline GIF packet helpers on the +0x7820 packet state.

#ifndef RECOVERED_SCREFC_EDGE_DETECT_CPP
#define RECOVERED_SCREFC_EDGE_DETECT_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_EDGE_DETECT : public SCREFC_HDR {
public:
    unsigned int thick_h;
    unsigned int thick_v;
    unsigned int color;
    unsigned int type;
    unsigned char object_id[10];
    unsigned char _pad1_2[2];
    int ___DATA_END___;
};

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
    void make_clut(unsigned int *clut, unsigned char *id);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void screfc_edge_detect(SCREFC_EDGE_DETECT *pWk);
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

void classSCREFC::screfc_edge_detect(SCREFC_EDGE_DETECT *pWk)
{
    pkt_open(0, 1, 0xe);
    if (pWk->type == 0) {
        unsigned int clut[256];
        unsigned int d;

        make_clut(clut, pWk->object_id);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                d = (i * (clut[i] >> 24)) >> 7;
                clut[i] = d + ((d ^ 0xff) << 8);
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad(0x31000078 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(((u_long)calc_2n(512) << 26 | 0x1b20000) | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(96, 21);
        pkt_ad(790, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0, 3);
                pkt_ad(0x79007000, 13);
                pkt_ad(0x0e002000, 3);
                pkt_ad(0x87009000UL, 5);
            }
        }
        pkt_ad(0, 63);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(0, 70);
        pkt_ad(161 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 6; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        pkt_ad(1, 70);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x120f00 | (u_long)calc_2n(224) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad((u_long)(pWk->color >> 24) | 0x8000 | (u_long)(pWk->color >> 24) << 32, 59);
        pkt_ad(SCIS, 9);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(96, 21);
        pkt_ad(0x80000000UL, 1);
        pkt_ad(68 | (128UL << 32), 67);
        pkt_ad(854, 0);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e102010, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        pkt_ad(0x8000 | (128UL << 32), 59);
    }
    if (pWk->type == 1) {
        unsigned int clut[256];
        unsigned int d;

        make_clut(clut, pWk->object_id);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                d = (i * (clut[i] >> 24)) >> 7;
                clut[i] = d + (d << 8) + (d << 16);
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad(0x31000078 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x1b20000 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0, 21);
        pkt_ad(790, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0x79007000, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(0x87009000UL, 5);
            }
        }
        pkt_ad(0, 63);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                clut[i] = *(unsigned char *)&clut[i];
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(0, 70);
        pkt_ad(161 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad((u_long)((pWk->thick_h + 1792) << 4) | 0xffffffff79000000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad((u_long)((pWk->thick_h + 2304) << 4) | 0xffffffff87000000UL, 5);
            }
        }
        pkt_ad(0, 63);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                clut[i] <<= 8;
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(0, 70);
        pkt_ad(161 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad((u_long)((pWk->thick_v + 1936) << 4) << 16 | 0xffffffff00007000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad((u_long)((pWk->thick_v + 2160) << 4) << 16 | 0xffffffff00009000UL, 5);
            }
        }
        pkt_ad(0, 63);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                clut[i] <<= 8;
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(0, 70);
        pkt_ad(161 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(((u_long)((pWk->thick_h + 1792) << 4) | (u_long)((pWk->thick_v + 1936) << 4) << 16) | 0xffffffff00000000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(((u_long)((pWk->thick_h + 2304) << 4) | (u_long)((pWk->thick_v + 2160) << 4) << 16) | 0xffffffff00000000UL, 5);
            }
        }
        pkt_ad(0, 63);
        pkt_ad(1, 70);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x120f00 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x00ffffff00080078UL, 77);
        pkt_ad(0x8080 | (128UL << 32), 59);
        pkt_ad(SCIS, 9);
        pkt_ad(0x30000, 72);
        pkt_ad(96, 21);
        pkt_ad(790, 0);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e102010, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                clut[i] = (i << 24) + 0x808080;
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x1b20f00 | (u_long)calc_2n(224) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad(SCIS, 9);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(68 | (128UL << 32), 67);
        pkt_ad((u_long)(pWk->color & 0xff) | (u_long)(pWk->color >> 8 & 0xff) << 8 | (u_long)(pWk->color >> 16 & 0xff) << 16 | (u_long)(pWk->color >> 24 & 0xff) << 24, 1);
        pkt_ad(854, 0);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 6; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        pkt_ad(0x8000 | (128UL << 32), 59);
    }
}

#endif

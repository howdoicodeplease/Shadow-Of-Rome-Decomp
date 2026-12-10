// Recovered from c_screfc.cpp: screfc_edge_antialiase at 0x2c8c50, 10152 bytes.

// Recovered from c_screfc.cpp: screfc_edge_antialiase at 0x2c8c50, 10152 bytes.
// Edge antialias screen effect. A non-zero type builds the level/level_t
// alpha ramp through make_clut; type 0 uses a fixed ramp. Both then draw
// 32/64-pixel strips; mode 1 shows the alpha plane via debug_show_alpha.
// pkt_open/pkt_ad are the inline GIF packet helpers on the +0x7820 packet state.

#ifndef RECOVERED_SCREFC_EDGE_ANTIALIASE_CPP
#define RECOVERED_SCREFC_EDGE_ANTIALIASE_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_EDGE_ANTIALIASE : public SCREFC_HDR {
public:
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned int alpha;
    unsigned int mode;
    unsigned char level[16];
    unsigned char level_t[16];
    unsigned int level_num;
    unsigned int type;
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
    void make_clut(unsigned int *pClut, unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num);
    void debug_show_alpha(unsigned int fbp, unsigned int w, unsigned int h);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void screfc_edge_antialiase(SCREFC_EDGE_ANTIALIASE *pWk);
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

void classSCREFC::screfc_edge_antialiase(SCREFC_EDGE_ANTIALIASE *pWk)
{
    pkt_open(0, 1, 0xe);
    if (pWk->type) {
        unsigned int clut[256];
        unsigned int t_clut[256];

        pkt_ad(0x31000078 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x20000 | (u_long)calc_2n(224) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(96, 21);
        pkt_ad(790, 0);
        pkt_ad(0x80808080UL, 1);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0x79007000, 13);
                pkt_ad(0x0e102010, 3);
                pkt_ad(0x87009000UL, 5);
            }
        }
        pkt_ad(0, 63);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x20000) | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0, 21);
        pkt_ad(0, 70);
        pkt_ad(161 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(0x80808080UL, 1);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        pkt_ad(1, 70);
        pkt_ad(255UL << 32, 59);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x220f00 | (u_long)calc_2n(448) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x01bf000001ff0000UL, 65);
        pkt_ad(0x00003fff02080078UL, 77);
        pkt_ad(0x7fc00a | (1788UL << 32), 9);
        pkt_ad(790, 0);
        pkt_ad(0, 21);
        {
            unsigned int j;
            for (j = 0; j < mEnv.scissor_r >> 5; j++) {
                pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x1c0UL << 48, 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007080UL, 13);
                pkt_ad(0x1c092009, 3);
                pkt_ad(0xffffffff95009080UL, 5);
            }
        }
        pkt_ad(0, 63);
        make_clut(t_clut, pWk->level, pWk->level_t, pWk->level_num);
        {
            unsigned int i;
            unsigned int v;
            for (i = 0; i < 256; i++) {
                v = i;
                if (i & 0x80) {
                    v = (i ^ 0xff) + 1;
                }
                clut[i] = t_clut[v * 2];
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x1b20f00 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x7fc00a | (892UL << 32), 9);
        pkt_ad(0x00ffffff00080078UL, 77);
        pkt_ad(0x50000, 72);
        pkt_ad(790, 0);
        pkt_ad(0, 21);
        {
            unsigned int j;
            for (j = 0; j < mEnv.scissor_r >> 6; j++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        pkt_ad(0, 63);
        if (pWk->mode == 1) {
            debug_show_alpha(120, 512, 224);
            return;
        }
        pkt_ad(0x8000 | (128UL << 32), 59);
        pkt_ad(0x30000, 72);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x120000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad(96, 21);
        pkt_ad(790, 0);
        pkt_ad(SCIS, 9);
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
        pkt_ad((u_long)calc_2n(512) << 26 | 0x20f00 | (u_long)calc_2n(224) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad(96, 21);
        pkt_ad(68 | (128UL << 32), 67);
        pkt_ad(854, 0);
        if (pWk->mode == 2) {
            pkt_ad((u_long)(pWk->alpha >> 24) << 24, 1);
        } else {
            pkt_ad((u_long)(pWk->alpha >> 24) << 24 | 0x808080, 1);
        }
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e002000, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
    } else {
        unsigned int clut[256];

        pkt_open(0, 1, 0xe);
        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                if (i < 128) {
                    clut[i] = 0x8080;
                } else {
                    clut[i] = i | (i ^ 0x7f) << 8;
                }
            }
        }
        trans_clut(mClut_adr, clut);
        pkt_ad(0x31000078 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0xff00000000080078UL, 77);
        pkt_ad((u_long)calc_2n(512) << 26 | 0x1b20000 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(96, 21);
        pkt_ad(790, 0);
        pkt_ad(SCIS, 9);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0x79007000, 13);
                pkt_ad(0x0e102010, 3);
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
        pkt_ad(0x00ffffff00080078UL, 77);
        pkt_ad(0x8080 | (128UL << 32), 59);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(96, 21);
        pkt_ad(0x80000000UL, 1);
        pkt_ad(68 | (128UL << 32), 67);
        pkt_ad(854, 0);
        pkt_ad(0x7fc00a | (892UL << 32), 9);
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
        pkt_ad(0x00ffffff00080078UL, 77);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x3c000, 72);
        pkt_ad(0, 21);
        pkt_ad(790, 0);
        pkt_ad(SCIS, 9);
        pkt_ad(0, 1);
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 6; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16)), 65);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
        if (pWk->mode == 1) {
            debug_show_alpha(120, 512, 224);
            return;
        }
        pkt_ad(0x8000 | (128UL << 32), 59);
        pkt_ad(0x30000, 72);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x120000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080078UL, 77);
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
        pkt_ad((u_long)calc_2n(512) << 26 | 0x20f00 | (u_long)calc_2n(224) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad(96, 21);
        pkt_ad(68 | (128UL << 32), 67);
        pkt_ad(854, 0);
        if (pWk->mode == 2) {
            pkt_ad((u_long)(pWk->alpha >> 24) << 24, 1);
        } else {
            pkt_ad((u_long)(pWk->alpha >> 24) << 24 | 0x808080, 1);
        }
        {
            unsigned int i;
            for (i = 0; i < mEnv.scissor_r >> 5; i++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16)), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x0e002000, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
    }
}

#endif

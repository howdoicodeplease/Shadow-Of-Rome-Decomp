// Recovered from c_screfc.cpp: screfc_anti_flicker at 0x2d0a00, 2408 bytes.
// screfc_anti_flicker: video mode read as member of an 8-byte-aligned struct at 0x551400

// screfc_anti_flicker at 0x2d0a00.
#ifndef RECOVERED_SCREFC_ANTI_FLICKER_CPP
#define RECOVERED_SCREFC_ANTI_FLICKER_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_ANTI_FLICKER : public SCREFC_HDR {
public:
    unsigned int color;
    int slide_l;
    int slide_t;
    int slide_r;
    int slide_b;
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
    void pkt_st(float s, float t);
    void screfc_anti_flicker(SCREFC_ANTI_FLICKER *pWk);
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

inline void classSCREFC::pkt_st(float s, float t)
{
    ((float *)pkt.pCur)[0] = s;
    ((float *)pkt.pCur)[1] = t;
    ((u_long *)pkt.pCur)[1] = 2;
    pkt.pCur += 16;
}

struct SYS_VIDEO { unsigned short pad; unsigned char mode; unsigned char x; u_long y; };
extern SYS_VIDEO DAT_00551400;

#define RGBAQ(r, g, b, a, q) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24 | (u_long)(q) << 32)
#define XYZS(j) ((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)((j) * 32) | (u_long)((j) * 32 + 31) << 16)))

void classSCREFC::screfc_anti_flicker(SCREFC_ANTI_FLICKER *pWk)
{
    float mh;

    pkt_open(0, 1, 0xe);
    pkt_ad(128 | (128UL << 32), 59);
    if (DAT_00551400.mode == 2) {
        pkt_ad((u_long)calc_2n(256) << 30 | ((u_long)calc_2n(512) << 26 | 0x120700) | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    } else {
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x120700) | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    }
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    if (DAT_00551400.mode == 2) {
        pkt_ad(0x7fc00a | (1020UL << 32), 9);
    } else {
        pkt_ad((u_long)mEnv.scissor_t << 24 | 0x7fc00a | (u_long)(mEnv.scissor_b - 1) << 34, 9);
    }
    pkt_ad(68 | (128UL << 32), 67);
    if (DAT_00551400.mode == 2) {
        mh = 256.0f / (float)(1 << calc_2n(256));
    } else {
        mh = 224.0f / (float)(1 << calc_2n(224));
    }
    if (pWk->slide_l | pWk->slide_b | pWk->slide_r | pWk->slide_t) {
        float sl, sr, st, sb;

        pkt_ad(96, 21);
        pkt_ad(598, 0);
        sl = (float)pWk->slide_l / 4000.0f;
        sr = (float)pWk->slide_r / 4000.0f;
        st = (float)pWk->slide_t / 4000.0f;
        sb = (float)pWk->slide_b / 4000.0f;
        for (unsigned int j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad(XYZS(j), 65);
            pkt_st(sl, st);
            pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 0x3f800000), 1);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_st(1.0f + sr, mh + sb * mh);
            pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 0x3f800000), 1);
            pkt_ad(0xffffffff87009000UL, 5);
        }
    } else {
        pkt_ad(0, 21);
        pkt_ad(854, 0);
        pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 128), 1);
        for (unsigned int j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad(XYZS(j), 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            if (DAT_00551400.mode == 2) {
                pkt_ad(0x10092009, 3);
            } else {
                pkt_ad(0x0e092009, 3);
            }
            pkt_ad(0xffffffff87009000UL, 5);
        }
    }
}

#endif

// Recovered from c_screfc.cpp: depth_of_field_blur at 0x2bb2d0, 1980 bytes.
// tools thread clean C

#ifndef RECOVERED_DEPTH_OF_FIELD_BLUR_CPP
#define RECOVERED_DEPTH_OF_FIELD_BLUR_CPP

// depth_of_field_blur at 0x2bb2d0

#include "include/vu0.h"

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

enum SCREFC_REDUCTION_FILTER { SCREFC_REDUCTION_FILTER_0, SCREFC_REDUCTION_FILTER_1, SCREFC_REDUCTION_FILTER_2, SCREFC_REDUCTION_FILTER_3 };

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
    SCREFC_MODULE *pModule;     // +0x7840
    unsigned char za_cache;     // +0x7844
    unsigned char pad7845[0x78b4 - 0x7845];
    SCREFC_ENV mEnv;            // +0x78b4
    unsigned int mClut_adr;     // +0x78d0
    unsigned char pad78d4[0x7a00 - 0x78d4];
    u_long128 mTbl_ls_color[256];   // +0x7a00
    float mTbl_ls_normal[72][4];    // +0x8a00

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void pkt_mark();
    void trans_clut(unsigned int adr, unsigned int *clut);
    void make_clut(unsigned int *clut, unsigned int *color, unsigned char *color_t, unsigned int color_num, unsigned char *alpha, unsigned char *alpha_t, unsigned int alpha_num);
    void pkt_st(float s, float t);
    void pkt_mark_ad(u_long data, u_long reg);
    unsigned int calc_2n(int n);
    unsigned int za_tbp();
    void pkt_rgba(u_long128 c);
    void pkt_uv(int u, int v);
    void pkt_xyz(int x, int y);
    void pkt_xyz_adc(int x, int y);
    void make_clut(unsigned int *pClut, unsigned char *pA, unsigned char *pT, unsigned int num);
    void make_clut(unsigned int *pClut, unsigned char *pId);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
    void direct_copy(unsigned int dest, unsigned int src, unsigned int w, unsigned int h, unsigned int mask);
    void pkt_mark_ad2(u_long data, u_long reg);
    void depth_of_field_blur(unsigned int z1, unsigned int z2, unsigned int color);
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

#define SCIS ((u_long)(mEnv.scissor_b - 1) << 34 | ((u_long)mEnv.scissor_t << 24 | ((u_long)mEnv.scissor_l << 4 | 0xa | (u_long)(mEnv.scissor_r - 1) << 14)))
#define XYZ(x, y, z) ((u_long)(x) | (u_long)(y) << 16 | (u_long)(z) << 32)
#define RGBAQ(r, g, b, a, q) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24 | (u_long)(q) << 32)

void classSCREFC::depth_of_field_blur(unsigned int z1, unsigned int z2, unsigned int color)
{
    pkt_open(0, 1, 0xe);

    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x50000, 72);
    pkt_ad(0x1080078, 77);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x120000) | 4UL << 32 | 1UL << 61, 7);
    pkt_ad(96, 21);
    pkt_ad(0x64 | (u_long)((color >> 24) & 0xff) << 32, 67);
    pkt_ad(SCIS, 9);
    pkt_ad(854, 0);
    pkt_ad(RGBAQ(color & 0xff, (color >> 8) & 0xff, (color >> 16) & 0xff, 0x80, 1), 1);
    for (unsigned int i = 0; i < mEnv.scissor_r >> 5; i++) {
        pkt_ad((u_long)(i << 5) | (u_long)((i << 5) + 31) << 16 | (u_long)mEnv.scissor_t << 32 | (u_long)(mEnv.scissor_b - 1) << 48, 65);
        pkt_ad(0, 3);
        pkt_ad(XYZ(1792 << 4, 1936 << 4, z1), 13);
        pkt_ad(0xe002000, 3);
        pkt_ad(XYZ(2304 << 4, 2160 << 4, z1), 5);
    }
    pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
    pkt_ad(0, 63);
    pkt_ad(0x1080000, 77);
    pkt_ad(((u_long)calc_2n(512) << 26 | 0x120f00) | (u_long)calc_2n(224) << 30 | 4UL << 32 | 1UL << 61, 7);
    pkt_ad(854, 0);
    for (unsigned int i = 0; i < mEnv.scissor_r >> 5; i++) {
        pkt_ad((u_long)(i << 5) | (u_long)((i << 5) + 31) << 16 | (u_long)mEnv.scissor_t << 32 | (u_long)(mEnv.scissor_b - 1) << 48, 65);
        pkt_ad(0x100010, 3);
        pkt_ad(XYZ(1792 << 4, 1936 << 4, z2), 13);
        pkt_ad(0xe102010, 3);
        pkt_ad(XYZ(2304 << 4, 2160 << 4, z2), 5);
    }
    pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
    pkt_ad(0, 63);
}

#endif

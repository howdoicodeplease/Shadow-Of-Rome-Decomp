// Recovered from c_screfc.cpp: screfc_cross_fade at 0x2be0e0, 3340 bytes.
// Fable clean C

// Recovered from c_screfc.cpp: screfc_cross_fade at 0x2d8b40, 8716 bytes.

// Recovered from c_screfc.cpp: screfc_cross_fade at 0x2d8b40, 8716 bytes.
// After-image (motion trail) screen effect. Reduces the frame, builds the
// alpha and object-id CLUTs, accumulates the three p_rate channels into
// work buffers behind the reduced image, converts them with rgb_to_alpha and
// blends the result back over the screen with pWk->power.
// pkt_open/pkt_ad/pkt_mark are the inline GIF packet helpers.

#ifndef RECOVERED_SCREFC_CROSS_FADE_CPP
#define RECOVERED_SCREFC_CROSS_FADE_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_CROSS_FADE : public SCREFC_HDR {
public:
    unsigned int frame;             // +0x10
    unsigned int color;             // +0x14
    int ___DATA_END___;             // +0x18
    unsigned int start;             // +0x1c
    float rate;                     // +0x20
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

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void pkt_mark();
    void pkt_mad(u_long data, u_long reg);
    void make_clut(unsigned int *pClut, unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num);
    void make_clut(unsigned int *pClut, unsigned char *pId);
    void rgb_to_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int mode);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
    void screfc_cross_fade(SCREFC_CROSS_FADE *pWk);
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

inline void classSCREFC::pkt_mark()
{
    if (pModule) {
        pModule->mark[pModule->mark_pt++] = (int)(pkt.pCur - pModule->pBase) / 16;
    }
}

// TEX0 low bits for a work buffer used as a texture: TBP0 from the frame
// page, TBW 4, PSM 0x1b.
static inline u_long tex0_work(unsigned int fbp)
{
    return (u_long)(fbp << 5) | 0x1b10000;
}

// Mark the current packet position, then add one register write there.
inline void classSCREFC::pkt_mad(u_long data, u_long reg)
{
    pkt_mark();
    pkt_ad(data, reg);
}

void classSCREFC::screfc_cross_fade(SCREFC_CROSS_FADE *pWk)
{
    unsigned int clut[256];
    unsigned int ofs;

    pkt_open(0, 1, 0xe);
    {
        unsigned int i;
        for (i = 0; i < 256; i++) {
            clut[i] = i + (i << 8) + (i << 16) + (i << 24);
        }
    }
    trans_clut(mClut_adr, clut);
    ofs = (int)((1 << calc_2n(256)) * (1 << calc_2n(112))) / 2048;
    pkt_ad(0x31000000 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(0xff00000000040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | 0x1b10700) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 21);
    pkt_ad(790, 0);
    pkt_ad(0, 9);
    {
        unsigned int i;
        for (i = 0; i < 4; i++) {
            pkt_ad((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_ad(0xffffff0000040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | tex0_work(ofs + 56)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 21);
    pkt_ad(790, 0);
    pkt_ad(0, 9);
    {
        unsigned int i;
        for (i = 0; i < 4; i++) {
            pkt_ad((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_ad(0xff00ffff00040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | tex0_work(ofs * 2 + 56)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 21);
    pkt_ad(790, 0);
    pkt_ad(0, 9);
    {
        unsigned int i;
        for (i = 0; i < 4; i++) {
            pkt_ad((u_long)(i * 64) | (u_long)(i * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_ad(96, 21);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x10f00 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_mad((u_long)(unsigned int)(pWk->rate * (float)(pWk->color >> 24)) << 32 | 100, 67);
    pkt_ad(854, 0);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0xdfUL << 48, 65);
            pkt_ad(0xc000c, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x70c100c, 3);
            pkt_ad(0xffffffff87009000UL, 5);
        }
    }
}

#endif

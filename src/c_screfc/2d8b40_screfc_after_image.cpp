// Recovered from c_screfc.cpp: screfc_after_image at 0x2d8b40, 8716 bytes.

// Recovered from c_screfc.cpp: screfc_after_image at 0x2d8b40, 8716 bytes.
// After-image (motion trail) screen effect. Reduces the frame, builds the
// alpha and object-id CLUTs, accumulates the three p_rate channels into
// work buffers behind the reduced image, converts them with rgb_to_alpha and
// blends the result back over the screen with pWk->power.
// pkt_open/pkt_ad/pkt_mark are the inline GIF packet helpers.

#ifndef RECOVERED_SCREFC_AFTER_IMAGE_CPP
#define RECOVERED_SCREFC_AFTER_IMAGE_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_AFTER_IMAGE : public SCREFC_HDR {
public:
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[16];
    unsigned int p_rate;
    unsigned int c_rate;
    unsigned char bias;
    unsigned char power;
    unsigned char reserved[2];
    int ___DATA_END___;
    unsigned int count;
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
    void make_clut(unsigned int *pClut, unsigned char *pAlpha, unsigned char *pAlpha_t, unsigned int alpha_num);
    void make_clut(unsigned int *pClut, unsigned char *pId);
    void rgb_to_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int mode);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
    void screfc_after_image(SCREFC_AFTER_IMAGE *pWk);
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

void classSCREFC::screfc_after_image(SCREFC_AFTER_IMAGE *pWk)
{
    unsigned int ofs;
    unsigned int j;
    unsigned int clut[256];

    pkt_open(0, 1, 0xe);
    ofs = (int)((1 << calc_2n(256)) * (1 << calc_2n(112))) / 2048;
    reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_3, 152, 0);
    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x210f00 | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x2040088, 77);
    pkt_ad(0x3fc005 | (1788UL << 32), 9);
    pkt_ad(790, 0);
    for (j = 0; j < 8; j++) {
        pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0xffUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007080UL, 13);
        pkt_ad(0x1c091009, 3);
        pkt_ad(0xffffffff95008080UL, 5);
    }
    pkt_ad(0, 63);
    make_clut(clut, pWk->alpha, pWk->alpha_t, pWk->alpha_num);
    trans_clut(mClut_adr, clut);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x1b11100 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad(137 | (128UL << 32), 67);
    pkt_ad(854, 0);
    {
        unsigned int j;
        for (j = 0; j < 4; j++) {
            pkt_ad((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    pkt_ad(0, 63);
    make_clut(clut, pWk->object_id);
    trans_clut(mClut_adr, clut);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad((u_long)mEnv.scissor_t << 24 | 0x7fc00a | (u_long)(mEnv.scissor_b - 1) << 34, 9);
    pkt_ad(137 | (128UL << 32), 67);
    pkt_ad(854, 0);
    pkt_ad(0, 21);
    {
        unsigned int j;
        for (j = 0; j < 4; j++) {
            pkt_ad((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0xe092009, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    pkt_ad(0, 63);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x10f00 | (u_long)calc_2n(112) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad(790, 0);
    pkt_ad((u_long)(pWk->c_rate & 0xff) | (u_long)(pWk->c_rate >> 8 & 0xff) << 8 | (u_long)(pWk->c_rate >> 16 & 0xff) << 16 | 0x8080000000UL, 1);
    {
        unsigned int j;
        for (j = 0; j < 4; j++) {
            pkt_ad((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    pkt_ad(0, 63);
    {
        unsigned int i;
        for (i = 0; i < 256; i++) {
            clut[i] = i + (i << 8) + (i << 16) + (i << 24);
        }
    }
    trans_clut(mClut_adr, clut);
    pkt_ad(0x31000000 | (1UL << 32), 79);
    pkt_mark();
    pkt_ad(0x30000, 72);
    pkt_ad(0xffff00ff00040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | 0x1b10700) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 21);
    pkt_mark();
    pkt_ad(854, 0);
    pkt_ad(0, 9);
    pkt_ad((u_long)(pWk->p_rate >> 8 & 0xff) << 32 | 104, 67);
    {
        unsigned int i;
        for (i = 0; i < 8; i++) {
            pkt_ad((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16 | 0x6fUL << 48, 65);
            pkt_mark();
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_mark();
            pkt_ad(0x7081008, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_ad(0xffffff0000040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | tex0_work(ofs + 56)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 9);
    pkt_ad((u_long)(pWk->p_rate & 0xff) << 32 | 104, 67);
    {
        unsigned int i;
        for (i = 0; i < 8; i++) {
            pkt_ad((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16 | 0x6fUL << 48, 65);
            pkt_mark();
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_mark();
            pkt_ad(0x7081008, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_ad(0xff00ffff00040078UL, 77);
    pkt_ad((u_long)calc_2n(112) << 30 | ((u_long)calc_2n(256) << 26 | tex0_work(ofs * 2 + 56)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0, 9);
    pkt_ad((u_long)(pWk->p_rate >> 16 & 0xff) << 32 | 104, 67);
    {
        unsigned int i;
        for (i = 0; i < 8; i++) {
            pkt_ad((u_long)(i * 32) | (u_long)(i * 32 + 31) << 16 | 0x6fUL << 48, 65);
            pkt_mark();
            pkt_ad(0x80008, 3);
            pkt_ad(0x79007000, 13);
            pkt_mark();
            pkt_ad(0x7081008, 3);
            pkt_ad(0x80008000UL, 5);
        }
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0x31000000 | (1UL << 32), 79);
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
    pkt_ad(0x00ffffff00040038UL, 77);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x11100 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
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
    rgb_to_alpha(ofs + 56, 120, 1 << calc_2n(256), 1 << calc_2n(112), 0);
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
    rgb_to_alpha(ofs * 2 + 56, 120, 1 << calc_2n(256), 1 << calc_2n(112), 2);
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
    pkt_ad(96, 21);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x10f00 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad((u_long)pWk->power << 32 | 104, 67);
    pkt_ad(854, 0);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0x100010, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7101010, 3);
            pkt_ad(0xffffffff87009000UL, 5);
        }
    }
    pWk->count = 0;
}

#endif

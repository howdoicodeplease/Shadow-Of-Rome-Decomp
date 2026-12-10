// Recovered from c_screfc.cpp: screfc_focus at 0x2c1870, 6144 bytes.
// fable clean C

#ifndef RECOVERED_SCREFC_FOCUS_CPP
#define RECOVERED_SCREFC_FOCUS_CPP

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

class SCREFC_FOCUS : public SCREFC_HDR {
public:
    unsigned int reserve;
    float out_start_z;
    float out_end_z;
    float range;
    unsigned int detail;
    unsigned int power;
    unsigned int color;
    float in_start_z;
    float in_end_z;
    float distance;
    unsigned int scope;
    unsigned int type;
    float target[4];
    int ___DATA_END___;
};


class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
    void init(unsigned int seed);
};
extern classRANDOM DAT_00544840;
extern "C" void next_table(classRANDOM *);
extern "C" float FUN_0011f6b0(float);
extern "C" float Vu0_vector_length(float *);

inline unsigned int rand_u32(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

inline unsigned int rand_gray(classRANDOM * pRnd)
{
    unsigned int c;

    c = rand_u32(pRnd) & 0xff;
    return c + (c << 8) + (c << 16) + 0x80000000;
}

extern float DAT_004e4820;
extern float DAT_004e4824;
extern float DAT_0053e840[4096];
extern float DAT_004d39b0[4][4];
extern "C" float FUN_0011f858(float);
extern "C" float FUN_0011f798(float);
extern "C" float FUN_0011f870(float, float);
extern "C" void sceVu0ClampVector(float *v0, float *v1, float min, float max);
extern "C" float sqrtf(float);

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
    void pkt_mark_st(float s, float t);
    void pkt_ad_copy(u_long data, u_long reg);
    void screfc_focus(SCREFC_FOCUS *pWk);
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

inline unsigned int classSCREFC::za_tbp()
{
    return za_cache ? 0x700 : 0xf00;
}

inline void classSCREFC::pkt_rgba(u_long128 c)
{
    pkt_mark();
    *(u_long128 *)pkt.pCur = c;
    pkt.pCur += 16;
}

inline void classSCREFC::pkt_uv(int u, int v)
{
    ((int *)pkt.pCur)[0] = u;
    ((int *)pkt.pCur)[1] = v;
    pkt.pCur += 16;
}

inline void classSCREFC::pkt_xyz_adc(int x, int y)
{
    *(u_long128 *)pkt.pCur = 0;
    ((int *)pkt.pCur)[0] = x;
    ((int *)pkt.pCur)[1] = y;
    ((int *)pkt.pCur)[2] = -1;
    ((int *)pkt.pCur)[3] = -1;
    pkt.pCur += 16;
}

inline void classSCREFC::pkt_xyz(int x, int y)
{
    *(u_long128 *)pkt.pCur = 0;
    ((int *)pkt.pCur)[0] = x;
    ((int *)pkt.pCur)[1] = y;
    pkt.pCur += 16;
}

inline float zbuf_to_z(unsigned char idx)
{
    unsigned int z = ((idx ^ 0xff) << 8) | 0xff;
    float zmax = 16777215.0f;
    float zmin = 1.0f;
    float n = DAT_004e4820;
    float f = DAT_004e4824;
    float b = -(zmax * n - zmin * f) / (f - n);
    float a = n * (f * (zmax - zmin)) / (f - n);

    return a / ((float)z - b);
}

static inline int f2i(float f)
{
    union { float f; int i; } u;

    u.f = 12582912.0f + f;
    return u.i;
}

#define DEG2RAD(x) (2.0f * (3.14159274f * ((float)(x) / 360.0f)))

static inline float SinF(float r)
{
    return DAT_0053e840[f2i(651.8986f * r) & 0xfff];
}

static inline float CosF(float r)
{
    return DAT_0053e840[(f2i(651.8986f * r) + 1024) & 0xfff];
}

inline void classSCREFC::pkt_st(float s, float t)
{
    ((float *)pkt.pCur)[0] = s;
    ((float *)pkt.pCur)[1] = t;
    ((u_long *)pkt.pCur)[1] = 2;
    pkt.pCur += 16;
}

inline void classSCREFC::pkt_mark_ad(u_long data, u_long reg)
{
    u_long d = data;

    pkt_mark();
    pkt_ad(d, reg);
}

extern "C" int Vu0_rot_trans_pers_NClip(int *v0, float *v1, float *divw);
static inline u_long tex0_tbp(unsigned int tbp) { return (u_long)tbp | 0x1b20000; }
inline void classSCREFC::pkt_ad_copy(u_long data, u_long reg)
{
    u_long d = data;

    pkt_ad(d, reg);
}

inline void classSCREFC::pkt_mark_st(float s, float t)
{
    float ss = s;
    float tt = t;

    pkt_mark();
    pkt_st(ss, tt);
}

inline void classSCREFC::pkt_mark_ad2(u_long data, u_long reg)
{
    pkt_mark();
    pkt_ad(data, reg);
}

#define XYZ(x, y, z) ((u_long)(x) | (u_long)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(u) | (u_long)(v) << 16)
#define RGBAQ(r, g, b, a, q) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24 | (u_long)(q) << 32)

#define SCIS ((u_long)(mEnv.scissor_b - 1) << 34 | ((u_long)mEnv.scissor_t << 24 | ((u_long)mEnv.scissor_l << 4 | 0xa | (u_long)(mEnv.scissor_r - 1) << 14)))

void classSCREFC::screfc_focus(SCREFC_FOCUS *pWk)
{
    unsigned int i;
    sceVu0FVECTOR vpos;
    sceVu0FVECTOR wpos;
    sceVu0IVECTOR iv;
    float q;
    sceVu0FMATRIX inv;
    unsigned int clut[256];

    pkt_open(0, 1, 0xe);

    reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_1, 0, 0);

    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);

    for (i = 0; i < pWk->power; i++) {
        pkt_ad(((u_long)calc_2n(256) << 26 | 0x10f00) | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x40088, 77);
        pkt_ad(790, 0);
        for (unsigned int j = 0; j < 8; j++) {
            pkt_ad((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7001000, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
        pkt_ad(((u_long)calc_2n(256) << 26 | 0x11100) | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x40078, 77);
        pkt_ad(790, 0);
        for (unsigned int j = 0; j < 8; j++) {
            pkt_ad((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x100010, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7101010, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }

    if (pWk->type) {
        sceVu0CopyVector(wpos, pWk->target);
        wpos[3] = 1.0f;
        sceVu0ApplyMatrix(vpos, DAT_004d39b0, wpos);
    } else {
        vpos[0] = 0.0f;
        vpos[1] = 0.0f;
        vpos[2] = pWk->distance;
        vpos[3] = 1.0f;
        sceVu0InversMatrix(inv, DAT_004d39b0);
        sceVu0ApplyMatrix(wpos, inv, vpos);
    }

    if (pWk->scope) {
        Vu0_rot_trans_pers_NClip(iv, wpos, &q);
    }

    for (unsigned int i = 0; i < mEnv.za_level << 5; i++) {
        float dist = zbuf_to_z(i) - vpos[2];
        float rate;
        if (dist < 0.0f) {
            dist = -dist;
            rate = (dist - pWk->in_start_z) / (pWk->in_end_z - pWk->in_start_z);
        } else {
            rate = (dist - pWk->out_start_z) / (pWk->out_end_z - pWk->out_start_z);
        }
        if (rate < 0.0f) rate = 0.0f;
        if (rate > 1.0f) rate = 1.0f;
        if (pWk->scope) {
            clut[i] = (255 - (unsigned int)(127.0f * rate)) << 24;
        } else {
            clut[i] = (unsigned int)(127.0f * rate) << 24;
        }
    }
    trans_clut(mClut_adr, clut);

    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | ((u_long)za_tbp() | 0x1b20000)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x00ffffff00040078UL, 77);
    pkt_ad(96, 21);
    pkt_ad(790, 0);
    pkt_ad(SCIS, 9);
    for (unsigned int j = 0; j < 4; j++) {
        pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0x6fUL << 48, 65);
        pkt_ad(0, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0xe002000, 3);
        pkt_ad(0xffffffff80008000UL, 5);
    }
    pkt_ad(0x3fc00a | (444UL << 32), 9);

    if (pWk->scope) {
        int cx = (iv[0] - 28672) / 2;
        int cy = (iv[1] - 30976) / 2;
        float mx = (float)(1 << calc_2n(256));
        float my = (float)(1 << calc_2n(112));
        float cxf = (float)cx / (16.0f * mx);
        float cyf = (float)cy / (16.0f * my);

        for (unsigned int i = 0; i < 256; i++) {
            clut[i] = (i - 128) << 24;
        }
        trans_clut(mClut_adr, clut);

        pkt_ad(((u_long)calc_2n(256) << 26 | 0x1b10f00) | (u_long)calc_2n(112) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x00ffffff00040078UL, 77);
        pkt_ad(0, 21);
        pkt_ad(0x6f000000ff0000UL, 65);
        pkt_ad(541, 0);
        pkt_ad(0x3fc00a | (444UL << 32), 9);

        pkt_mark(); pkt_st(cxf, cyf);
        pkt_ad(0x3f80000080808080UL, 1);
        pkt_mark_ad2((long)(int)(16.0f * (1792.0f + cxf * mx)) | (long)(int)(16.0f * (1936.0f + cyf * my)) << 16 | 0xffffffffUL << 32, 13);

        float a = 0.0f;
        float aa = 6.2831855f / (float)pWk->detail;
        for (unsigned int i = 0; i <= pWk->detail; i++, a += aa) {
            pkt_mark_st(cxf + pWk->range * CosF(a), cyf + pWk->range * SinF(a));
            pkt_ad(0x3f80000000808080UL, 1);
            pkt_mark_ad((long)(int)(16.0f * (1792.0f + mx * (cxf + pWk->range * CosF(a)))) | (long)(int)(16.0f * (1936.0f + my * (cyf + pWk->range * SinF(a)))) << 16 | 0xffffffffUL << 32, 5);
        }
        pkt_ad(0, 63);

        for (unsigned int i = 0; i < 256; i++) {
            if (i < 128) {
                clut[i] = (127 - i) << 24;
            } else {
                clut[i] = 0x80000000;
            }
        }
        trans_clut(mClut_adr, clut);

        pkt_ad(((u_long)calc_2n(256) << 26 | 0x1b10f00) | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x00ffffff00040078UL, 77);
        pkt_ad(128UL << 32, 59);
        pkt_ad(790, 0);
        for (unsigned int j = 0; j < 4; j++) {
            pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0x6fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x7091009, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
        pkt_ad(0, 63);
    }

    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad(0x44 | (128UL << 32), 67);
    pkt_ad(((u_long)calc_2n(256) << 26 | 0x10f00) | (u_long)calc_2n(112) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad_copy(0xff00000000080000UL, 77);
    pkt_ad(96, 21);
    pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 1), 1);
    pkt_ad(854, 0);
    for (unsigned int j = 0; j < mEnv.scissor_r >> 5; j++) {
        pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16)), 65);
        pkt_ad(0xc000c, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0x70c100c, 3);
        pkt_ad(0xffffffff87009000UL, 5);
    }
    pkt_ad(0, 63);
    pkt_ad(128UL << 32, 59);
}

#endif

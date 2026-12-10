// Recovered from c_screfc.cpp: screfc_directional_glow at 0x2d5c30, 6776 bytes.
// fable clean C

#ifndef RECOVERED_SCREFC_DIRECTIONAL_GLOW_CPP
#define RECOVERED_SCREFC_DIRECTIONAL_GLOW_CPP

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

class SCREFC_DIRECTIONAL_GLOW : public SCREFC_HDR {
public:
    int pitch;
    int head;
    unsigned int border;
    unsigned int border2;
    unsigned int color;
    unsigned int feedback;
    unsigned int detail;
    unsigned int length;
    int scale;
    unsigned char diffuse;
    unsigned char ambient;
    unsigned short reserve;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[10];
    int pad_68[2];
    float tdir[4];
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
    void screfc_directional_glow(SCREFC_DIRECTIONAL_GLOW *pWk);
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

inline void classSCREFC::pkt_mark_ad2(u_long data, u_long reg)
{
    pkt_mark();
    pkt_ad(data, reg);
}

#define XYZ(x, y, z) ((u_long)(x) | (u_long)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(u) | (u_long)(v) << 16)
#define RGBAQ(r, g, b, a, q) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24 | (u_long)(q) << 32)

void classSCREFC::screfc_directional_glow(SCREFC_DIRECTIONAL_GLOW *pWk)
{
    sceVu0FVECTOR dir;
    pkt_open(0, 1, 0xe);




    pWk->tdir[0] = SinF(DEG2RAD(pWk->pitch));
    pWk->tdir[2] = CosF(DEG2RAD(pWk->pitch));
    pWk->tdir[1] = FUN_0011f798(DEG2RAD(pWk->head)) * sqrtf(pWk->tdir[0] * pWk->tdir[0] + pWk->tdir[2] * pWk->tdir[2]);
    sceVu0Normalize(pWk->tdir, pWk->tdir);



    pWk->tdir[3] = 0.0f; sceVu0ApplyMatrix(dir, DAT_004d39b0, pWk->tdir);
    sceVu0Normalize(dir, dir);

    sceVu0FVECTOR eye = { 0.0f, 0.0f, 1.0f, 0.0f };
    float dot = sceVu0InnerProduct(eye, dir);


    sceVu0FVECTOR d2;
    sceVu0CopyVector(d2, dir);
    d2[1] = 0.0f;
    sceVu0Normalize(d2, d2);
    float dx = sceVu0InnerProduct(d2, eye) * sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);


    float st = (dir[1] * (float)pWk->length + (float)pWk->scale * dot) / 5000.0f;
    float sb = (dir[1] * (float)pWk->length - (float)pWk->scale * dot) / 5000.0f;
    float sl = (dir[0] * (float)pWk->length + (float)pWk->scale * dx) / 5000.0f;
    float sr = (dir[0] * (float)pWk->length - (float)pWk->scale * dx) / 5000.0f;

    if (dot < 0.0f) dot = 0.0f;

    unsigned int amb = pWk->ambient;
    unsigned int lv = amb + (unsigned int)(dot * (float)(unsigned int)pWk->diffuse);

    if (lv > 255) lv = 255;




    reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_1, 0, 0);




    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad(((u_long)calc_2n(256) << 26 | 0x210f00) | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x2040088, 77);
    pkt_ad(0x3fc005 | (1788UL << 32), 9);
    pkt_ad(790, 0);

    for (unsigned int j = 0; j < 8; j++) {
        pkt_ad((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16 | 0xffUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007080UL, 13);
        pkt_ad(0x1c091009, 3);
        pkt_ad(0xffffffff95008080UL, 5);
    }
    pkt_ad(0, 63);




    unsigned int *pClut = (unsigned int *)0x70000000;
    make_clut(pClut, pWk->alpha, pWk->alpha_t, pWk->alpha_num);
    trans_clut(mClut_adr, pClut);

    pkt_ad(((u_long)calc_2n(256) << 26 | 0x1b11100) | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad(0x3fc00a | (444UL << 32), 9);
    pkt_ad(0x89 | (128UL << 32), 67);
    pkt_ad(854, 0);

    for (unsigned int j = 0; j < 4; j++) {
        pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0x6fUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0x7091009, 3);
        pkt_ad(0xffffffff80008000UL, 5);
    }
    pkt_ad(0, 63);





    unsigned int clut[256];
    make_clut(clut, pWk->object_id);
    trans_clut(mClut_adr, clut);

    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x40078, 77);
    pkt_ad((u_long)mEnv.scissor_t << 24 | 0x7fc00a | (u_long)(mEnv.scissor_b - 1) << 34, 9);
    pkt_ad(0x89 | (128UL << 32), 67);
    pkt_ad(854, 0);
    pkt_ad(0, 21);

    for (unsigned int j = 0; j < 4; j++) {
        pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0x6fUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0xe092009, 3);
        pkt_ad(0xffffffff80008000UL, 5);
    }
    pkt_ad(0, 63);




    unsigned int dw = 256;
    unsigned int dh = 112;
    unsigned int dt;

    for (dt = 0; dt < pWk->detail; dt++) {
        pkt_ad((u_long)(dw >> 6) << 14 | (u_long)((dt & 1) ? 4864 : 3840) | (u_long)calc_2n(dw) << 26 | (u_long)calc_2n(dh) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad((u_long)((dw / 2) >> 6) << 16 | (u_long)((dt & 1) ? 120 : 152), 77);
        pkt_ad(96, 21);
        pkt_ad((u_long)(dw - 1) << 14 | 10 | (u_long)(dh - 1) << 34, 9);
        pkt_ad(790, 0);

        for (unsigned int j = 0; j < (dw / 2) >> 5; j++) {
            pkt_ad((u_long)(dh - 1) << 48 | ((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16), 65);
            pkt_ad(0x100010, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(UV((dw << 4) + 16, (dh << 4) + 16), 3);
            pkt_ad(XYZ(((dw / 2) + 1792) << 4, ((dh / 2) + 1936) << 4, 0xffffffffUL), 5);
        }
        dw >>= 1;
        dh >>= 1;
    }

    if (pWk->detail & 1) {
        direct_copy(120, 152, dw, dh, 0);
    } else {
        direct_copy(152, 120, dw, dh, 0);
    }




    pkt_ad(128 | (128UL << 32), 59);
    pkt_ad(96, 21);
    pkt_ad((u_long)(dw - 1) << 14 | 10 | (u_long)(dh - 1) << 34, 9);
    pkt_ad(68 | (128UL << 32), 67);

    unsigned int flip = 0;

    float mh = 224.0f / (float)(1 << calc_2n(224));

    for (unsigned int i = 0; i < pWk->feedback; i++, flip ^= 1) {

        if (flip == 0) {
            direct_copy(136, 152, dw, dh, 0);
        } else {
            direct_copy(120, 152, dw, dh, 0);
        }

        pkt_ad((u_long)(dw >> 6) << 14 | (u_long)(flip ? 4352 : 3840) | 0x100000 | (u_long)calc_2n(dw) << 26 | (u_long)calc_2n(dh) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad((u_long)(dw >> 6) << 16 | (u_long)(flip ? 120 : 136), 77);
        pkt_ad(96, 21);
        pkt_ad(598, 0);

        float os = (float)flip / (float)dw;
        float ot = mh * ((float)flip / (float)dh);

        for (unsigned int j = 0; j < dw >> 5; j++) {
            pkt_ad((u_long)(dh - 1) << 48 | ((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16), 65);

            pkt_mark(); pkt_st(sl + os, st + ot);
            pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 0x3f800000), 1);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_mark(); pkt_st(1.0f + sr + os, ot + (mh + sb * mh));
            pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 0x3f800000), 1);
            pkt_ad(XYZ((dw + 1792) << 4, (dh + 1936) << 4, 0xffffffffUL), 5);
        }

        pkt_ad(0, 63);
    }




    pkt_mark_ad2(0x68 | (u_long)lv << 32, 67);
    pkt_ad(96, 21);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)(dw >> 6) << 14 | 0x100f00 | (u_long)calc_2n(dw) << 26 | (u_long)calc_2n(dh) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad((u_long)(dw - 1) << 14 | 10 | (u_long)(dh - 1) << 34, 9);
    pkt_ad(854, 0);

    for (unsigned int j = 0; j < mEnv.scissor_r >> 5; j++) {
        pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j << 5) | (u_long)((j << 5) + 31) << 16)), 65);
        pkt_ad(0, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(UV(dw << 4, dh << 4), 3);
        pkt_ad(0xffffffff87009000UL, 5);
    }
}

#endif

// Recovered from c_screfc.cpp: screfc_water at 0x2cef40, 5852 bytes.
// fable clean C

#ifndef RECOVERED_SCREFC_WATER_CPP
#define RECOVERED_SCREFC_WATER_CPP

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

class SCREFC_WATER : public SCREFC_HDR {
public:
    unsigned int mode;
    int amp_h;
    int amp_v;
    int spd;
    unsigned int blend;
    unsigned int color;
    float height;
    float end_z;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int detail_h;
    unsigned int detail_v;
    unsigned int reduction;
    unsigned char object_id[10];
    unsigned char _pad1_2[2];
    int water_id;
    int ___DATA_END___;
    int cnt_h;
    int cnt_v;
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
    void pkt_stp(float s, float t, u_long128 p);
    void pkt_p(u_long128 p);
    void pkt_ad_copy(u_long data, u_long reg);
    void screfc_water(SCREFC_WATER *pWk);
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
    float n = *(volatile float *)&DAT_004e4820;
    float f = *(volatile float *)&DAT_004e4824;
    float d = f - n;
    float b = -(zmax * n - zmin * f) / d;
    float a = n * (f * (zmax - zmin)) / d;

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

static inline int z_rate(float z, float s, float e) { return (int)(255.0f * ((z - s) / (e - s))); }
extern float DAT_004d3a70[4][4];
extern float DAT_004d38b0[4][4];
extern float DAT_004d38f0[4][4];
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern unsigned char DAT_00465960[32][32];
inline void classSCREFC::pkt_stp(float s, float t, u_long128 p)
{
    ((float *)pkt.pCur)[0] = s;
    ((float *)pkt.pCur)[1] = t;
    ((u_long *)pkt.pCur)[1] = (u_long)p;
    pkt.pCur += 16;
}
inline void classSCREFC::pkt_ad_copy(u_long data, u_long reg)
{
    u_long d = data;

    pkt_ad(d, reg);
}

inline void classSCREFC::pkt_p(u_long128 p)
{
    ((u_long *)pkt.pCur)[1] = (u_long)p;
    pkt.pCur += 16;
}
inline void classSCREFC::pkt_mark_ad2(u_long data, u_long reg)
{
    pkt_mark();
    pkt_ad(data, reg);
}

#define XYZ(x, y, z) ((u_long)(x) | (u_long)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(u) | (u_long)(v) << 16)
#define RGBAQ(r, g, b, a, q) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24 | (u_long)(q) << 32)

void classSCREFC::screfc_water(SCREFC_WATER *pWk)
{
    pkt_open(0, 1, 0xe);
    if (pWk->water_id) {
        float clipvolume[6][4] = {
            { 0.0f, 0.0f, 1.0f, 1.0f },
            { 0.0f, 0.0f, -1.0f, 1.0f },
            { 1.0f, 0.0f, 0.0f, 1.0f },
            { -1.0f, 0.0f, 0.0f, 1.0f },
            { 0.0f, 1.0f, 0.0f, 1.0f },
            { 0.0f, -1.0f, 0.0f, 1.0f },
        };
        float wk1[16][4];
        float wk2[16][4];
        float (*sv)[4] = wk1;
        float (*dv)[4] = wk2;
        int svn;
        int dvn;
        sceVu0FVECTOR p1 = { -500000.0f, pWk->height, -500000.0f, 1.0f };
        sceVu0FVECTOR p2 = { 500000.0f, pWk->height, -500000.0f, 1.0f };
        sceVu0FVECTOR p3 = { 500000.0f, pWk->height, 500000.0f, 1.0f };
        sceVu0FVECTOR p4 = { -500000.0f, pWk->height, 500000.0f, 1.0f };

        sceVu0ApplyMatrix(dv[0], DAT_004d38b0, p1);
        sceVu0ApplyMatrix(dv[1], DAT_004d38b0, p2);
        sceVu0ApplyMatrix(dv[2], DAT_004d38b0, p3);
        sceVu0ApplyMatrix(dv[3], DAT_004d38b0, p4);
        dvn = 4;
        for (int j = 0; j < 6; j++) {
            float (*tv)[4] = sv;
            sv = dv;
            dv = tv;
            svn = dvn;
            dvn = 0;
            sceVu0FVECTOR t0;
            sceVu0FVECTOR t1;
            sceVu0FVECTOR cv;
            float p0;
            float p1;

            sceVu0CopyVector(t0, sv[svn - 1]);
            Vu0CopyVectorMove(cv, clipvolume[j]);
            p0 = t0[3] * cv[3] + (t0[2] * cv[2] + (t0[0] * cv[0] + t0[1] * cv[1]));
            for (int i = 0; i < svn; i++) {
                Vu0CopyVectorMove(t1, sv[i]);
                p1 = t1[3] * cv[3] + (t1[2] * cv[2] + (t1[0] * cv[0] + t1[1] * cv[1]));
                if (!(p0 < 0.0f)) {
                    Vu0CopyVectorMove(dv[dvn], t0);
                    dvn++;
                }
                if (p0 * p1 <= 0.0f) {
                    float r = p0 / (p0 - p1);
                    dv[dvn][0] = t0[0] + r * (t1[0] - t0[0]);
                    dv[dvn][1] = t0[1] + r * (t1[1] - t0[1]);
                    dv[dvn][2] = t0[2] + r * (t1[2] - t0[2]);
                    dv[dvn][3] = t0[3] + r * (t1[3] - t0[3]);
                    dvn++;
                }
                Vu0CopyVectorMove(t0, t1);
                p0 = p1;
            }
            if (dvn < 3) {
                return;
            }
        }
        pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x50000, 72);
        pkt_ad_copy(0x00ffffff00080000UL, 77);
        pkt_ad(773, 0);
        pkt_ad((long)(int)((pWk->water_id + 119) | 128) << 24, 1);
        for (unsigned int i = 0; i < dvn; i++) {
            sceVu0FVECTOR p;
            sceVu0ApplyMatrix(p, DAT_004d38f0, dv[i]);
            p[0] /= p[3];
            p[1] /= p[3];
            p[2] /= p[3];
            pkt_ad(XYZ((unsigned int)(16.0f * p[0]), (unsigned int)(16.0f * p[1]), (unsigned int)p[2]), 5);
        }
        pkt_ad(0, 63);
    }
    unsigned int clut[256];
    make_clut(clut, pWk->object_id);
    for (unsigned int i = 0; i < 256; i++) {
        clut[i] ^= 0x80000000;
    }
    trans_clut(mClut_adr, clut);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x00ffffff30080078UL, 77);
    pkt_ad(0x7fc00a | (892UL << 32), 9);
    pkt_ad(0, 21);
    pkt_ad(790, 0);
    for (unsigned int j = 0; j < 8; j++) {
        pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0xdfUL << 48, 65);
        pkt_ad(0x80008, 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0xe092009, 3);
        pkt_ad(0xffffffff87009000UL, 5);
    }
    pkt_ad(0, 63);

    unsigned int dw = 512;
    unsigned int dh = 224;
    if (pWk->reduction) {
        dw >>= 1;
        dh >>= 1;
    }
    switch (pWk->reduction) {
    case 0:
        direct_copy(120, 0, 512, 224, 0xff000000);
        break;
    case 1:
        reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_1, 152, 0xff000000);
        break;
    case 2:
        reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_2, 152, 0xff000000);
        break;
    case 3:
        reduction(120, 0, 256, 112, 512, 224, SCREFC_REDUCTION_FILTER_3, 152, 0xff000000);
        break;
    }

    pkt_ad(0xff00000000080078UL, 77);
    pkt_ad(838, 0);
    pkt_ad(RGBAQ(pWk->blend & 0xff, (pWk->blend >> 8) & 0xff, (pWk->blend >> 16) & 0xff, 0, 0x3f800000), 1);
    pkt_ad((u_long)(pWk->blend >> 24) << 32 | 100, 67);
    pkt_ad(0x30000, 72);
    for (unsigned int j = 0; j < 8; j++) {
        pkt_ad((u_long)(j << 6) | (u_long)((j << 6) + 63) << 16 | 0xdfUL << 48, 65);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_ad(0xffffffff87009000UL, 5);
    }
    pkt_ad(120 | (1UL << 32), 79);
    pkt_ad(0x50000, 72);
    pkt_ad(96, 21);
    pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
    pkt_ad_copy(0xff00000000080000UL, 77);
    pkt_ad(((u_long)calc_2n(dw) << 26 | ((u_long)(dw >> 6) << 14 | 0xf00)) | (u_long)calc_2n(dh) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(604, 0);
    pkt_ad((u_long)(pWk->color >> 24) << 32 | 100, 67);
    pkt_ad(0x80 | (128UL << 32), 59);
    pkt_ad(RGBAQ(pWk->color & 0xff, (pWk->color >> 8) & 0xff, (pWk->color >> 16) & 0xff, pWk->color >> 24, 0x3f800000), 1);
    pkt_ad((u_long)(dw - 1) << 14 | 0xa | (u_long)(dh - 1) << 34, 9);
    pkt_open(1, 2, 0x52);

    unsigned int z = 0xffffff;
    int th = 1 << pWk->detail_h;
    int tv = 1 << pWk->detail_v;
    sceVu0FVECTOR wdir = { -1.0f, 0.0f, 0.0f, 0.0f };
    sceVu0ApplyMatrix(wdir, DAT_004d39b0, wdir);
    wdir[2] = 0.0f;
    sceVu0Normalize(wdir, wdir);
    pWk->cnt_h += (int)(wdir[0] * (float)pWk->spd);
    pWk->cnt_v += (int)(wdir[1] * (float)pWk->spd);
    int ox = (pWk->cnt_h >> 4) & (th - 1);
    int oy = (pWk->cnt_v >> 4) & (tv - 1);
    int oh = pWk->cnt_h >> (calc_2n(th) + 4);
    int ov = pWk->cnt_v >> (calc_2n(tv) + 4);
    pkt_mark();
    float rh_w = 1.0f / (16.0f * (float)(1 << calc_2n(512)));
    float rh_h = 1.0f / (16.0f * (float)(1 << calc_2n(224)));

    int ty;
    int dv;
    for (ty = -tv, dv = -1; ty <= 224; ty += tv, dv++) {
        int y = ty + oy;
        int v = (dv - ov) & 31;
        unsigned char *pDmap0 = DAT_00465960[v];
        unsigned char *pDmap1 = DAT_00465960[(v + 1) & 31];
        unsigned char *pDmap2 = DAT_00465960[(v + 2) & 31];
        int tx;
        int dh;
        for (tx = -th, dh = -1; tx <= 512; tx += th, dh++) {
            int x = tx + ox;
            int h = (dh - oh) & 31;
            int v0h0 = pDmap0[h];
            int v0h1 = pDmap0[(h + 1) & 31];
            int v1h0 = pDmap1[h];
            int v1h1 = pDmap1[(h + 1) & 31];
            int v2h0 = pDmap2[h];
            ((float *)pkt.pCur)[0] = rh_w * (float)(((x << 4) + 8) + ((pWk->amp_h * (v0h1 - v0h0)) >> 4));
            ((float *)pkt.pCur)[1] = rh_h * (float)(((y << 4) + 8) + ((pWk->amp_v * (v1h0 - v0h0)) >> 4));
            pkt_p(XYZ((x + 1792) << 4, (y + 1936) << 4, z));
            ((float *)pkt.pCur)[0] = rh_w * (float)(((x << 4) + 8) + ((pWk->amp_h * (v1h1 - v1h0)) >> 4));
            ((float *)pkt.pCur)[1] = rh_h * (float)((((y + tv) << 4) + 9) + ((pWk->amp_v * (v2h0 - v1h0)) >> 4));
            pkt_p(XYZ((x + 1792) << 4, (y + 1936 + tv) << 4, z));
        }
        pkt_p(XYZ((512 + ox + 1792) << 4, (y + 1936 + tv) << 4, z));
        pkt_p(XYZ((-th + ox + 1792) << 4, (y + 1936 + tv) << 4, z));
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
}

#endif

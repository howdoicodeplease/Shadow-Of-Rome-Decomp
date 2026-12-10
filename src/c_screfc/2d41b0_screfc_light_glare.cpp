// Recovered from c_screfc.cpp: screfc_light_glare at 0x2d41b0, 5312 bytes.
// fable clean C

#ifndef RECOVERED_SCREFC_LIGHT_GLARE_CPP
#define RECOVERED_SCREFC_LIGHT_GLARE_CPP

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

class SCREFC_LIGHT_GLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned int color_in;
    unsigned int color_out;
    float scale;
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned char cover[16];
    unsigned char cover_t[16];
    unsigned int cover_num;
    unsigned int reserve3;
    unsigned int detail;
    unsigned int cover_scale;
    float fluctuate;
    float speed;
    float shape1;
    float shape2;
    float shape3;
    unsigned int type;
    int ___DATA_END___;
    float angle;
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
    void screfc_light_glare(SCREFC_LIGHT_GLARE *pWk);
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
inline void classSCREFC::pkt_mark_ad2(u_long data, u_long reg)
{
    pkt_mark();
    pkt_ad(data, reg);
}

#define XYZ(x, y, z) ((u_long)(int)(x) | (u_long)(int)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(int)(u) | (u_long)(int)(v) << 16)
#define RGBA(r, g, b, a) ((u_long)(r) | (u_long)(g) << 8 | (u_long)(b) << 16 | (u_long)(a) << 24)

void classSCREFC::screfc_light_glare(SCREFC_LIGHT_GLARE *pWk)
{
    sceVu0IVECTOR iv;
    sceVu0FVECTOR vpos;
    float q;

    pkt_open(0, 1, 0xe);
    sceVu0ApplyMatrix(vpos, DAT_004d39b0, pWk->pos);
    Vu0_rot_trans_pers_NClip(iv, pWk->pos, &q);
    iv[0] = 0x8000;
    iv[1] = 0x8000;
    iv[2] = -1;
    {
        unsigned int sw;
        unsigned int sh;
        int u1;
        int u2;
        int v1;
        int v2;
        pkt_open(0, 1, 0xe);

        sw = pWk->cover_scale >> 1;
        sh = pWk->cover_scale >> 2;

        u1 = (((iv[0] >> 4) - 1792) - sw) << 4;
        u2 = (((iv[0] >> 4) - 1792) + sw) << 4;
        v1 = (((iv[1] >> 4) - 1936) - sh) << 4;
        v2 = (((iv[1] >> 4) - 1936) + sh) << 4;

        if (u1 < 0) u1 = 0;
        if (v1 < 0) v1 = 0;
        if (u2 <= 0) u2 = sw << 5;
        if (v2 <= 0) v2 = sh << 5;
        if (u1 >= 8192) u1 = 8192 - (int)(sw << 5);
        if (v1 >= 3584) v1 = 3584 - (int)(sh << 5);
        if (u2 > 8192) u2 = 8192;
        if (v2 > 3584) v2 = 3584;


        pkt_ad(0xa080078, 77);
        pkt_ad(774, 0);
        pkt_ad(0, 1);
        pkt_ad(0x310000b0 | (1UL << 32), 79);
        pkt_ad(0x30000, 72);
        pkt_ad(0xdf000001ff0000UL, 65);
        pkt_mark_ad2(XYZ(u1 + 28672, v1 + 30976, 0xffffffffUL), 13);
        pkt_mark_ad2(XYZ(u2 + 28672, v2 + 30976, 0xffffffffUL), 5);
        pkt_ad(0, 63);
        pkt_ad(0xa080078, 77);
        pkt_ad(0x50000, 72);
        pkt_ad(774, 0);
        pkt_ad(0xffffffffUL, 1);
        pkt_mark_ad2(XYZ(u1 + 28672, v1 + 30976, iv[2]), 13);
        pkt_mark_ad2(XYZ(u2 + 28672, v2 + 30976, iv[2]), 5);
        pkt_ad(0, 63);


        pkt_ad(0x100a8, 77);
        pkt_ad(((u_long)calc_2n(512) << 26 | 0xa20f00) | (u_long)calc_2n(224) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(255UL << 32, 59);
        pkt_ad(0, 21);
        pkt_ad(0x30000, 72);
        pkt_ad(0x7fc00a | (892UL << 32), 9);
        pkt_ad(790, 0);
        pkt_mark_ad2(UV(u1, v1), 3);
        pkt_ad(0xffffffff79007000UL, 13);
        pkt_mark_ad2(UV(u2, v2), 3);
        pkt_ad(0xffffffff7a007100UL, 5);
        pkt_ad(0, 63);


        pkt_ad(790, 0);
        pkt_ad(96, 21);
        pkt_ad(0x3c00a | (60UL << 32), 9);

        unsigned int sbuf = 168;


        for (unsigned int i = 0; i < 4; i++) {

            pkt_ad(0x100a9, 77);
            pkt_ad((u_long)mClut_adr << 37 | ((u_long)(sbuf << 5) | 0x58004000 | 13UL << 32) | 1UL << 61, 7);
            pkt_ad(0x100010, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x1100110, 3);
            pkt_ad(0xffffffff79807080UL, 5);
            pkt_ad(0, 63);

            sbuf = 169;

        }
    }
    {
        pkt_open(0, 1, 0xe);

        int cx = iv[0] - 28672;
        int cy = iv[1] - 30976;
        float cxf = (float)cx / (16.0f * (float)(1 << calc_2n(512)));
        float cyf = (float)cy / (16.0f * (float)(1 << calc_2n(224)));
        float fdw = 512.0f;
        float fdh = (float)(1 << calc_2n(224));
        float scale = pWk->scale * q;
        unsigned int clut[256];

        make_clut(clut, pWk->cover, pWk->cover_t, pWk->cover_num);
        trans_clut(mClut_adr, clut);

        pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad((u_long)mClut_adr << 37 | 0x2000000559b05520UL, 7);
        pkt_ad(0, 21);
        pkt_ad(861, 0);
        pkt_ad(0, 9);
        pkt_ad(128 | (128UL << 32), 59);

        switch (pWk->type) {
        case 0:
            pkt_ad(0x48 | (128UL << 32), 67);
            break;
        case 1:
            pkt_ad(0x42 | (128UL << 32), 67);
            break;
        case 2:
            pkt_ad(0x44 | (128UL << 32), 67);
            break;
        case 3:
            pkt_ad(0x46 | (128UL << 32), 67);
            break;
        default:
            pkt_ad(0x48 | (128UL << 32), 67);
            break;
        }

        float a = 0.05f;
        float aa = 6.2831855f / (float)pWk->detail;
        float mm;

        pWk->angle += pWk->speed;

        pkt_ad(0, 3);
        pkt_ad(RGBA(pWk->color_in & 0xff, (pWk->color_in >> 8) & 0xff, (pWk->color_in >> 16) & 0xff, (int)((pWk->color_in >> 24) & 0xff)), 1);
        pkt_mark_ad2((long)(int)(16.0f * (1792.0f + cxf * fdw)) | (long)(int)(16.0f * (1936.0f + cyf * fdh)) << 16 | 0xffffffffUL << 32, 13);

        float ss;
        for (unsigned int i = 0; i <= pWk->detail; i++, a += aa) {
            mm = scale * (1.0f - pWk->fluctuate * SinF(pWk->shape1 * ((pWk->angle + a) * CosF(7.0f * a * pWk->shape2))));
            if (i == 0) {
                ss = mm;
            }
            if (i == pWk->detail) {
                mm = ss;
            }
            pkt_ad(0, 3);
            pkt_ad(RGBA(pWk->color_out & 0xff, (pWk->color_out >> 8) & 0xff, (pWk->color_out >> 16) & 0xff, (int)((pWk->color_out >> 24) & 0xff)), 1);
            pkt_mark_ad((long)(int)(16.0f * (1792.0f + fdw * (cxf + mm * CosF(a)))) | (long)(int)(16.0f * (1936.0f + fdh * (cyf + mm * SinF(a)))) << 16 | 0xffffffffUL << 32, 5);
        }
    }
}

#endif

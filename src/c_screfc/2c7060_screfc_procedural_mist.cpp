// Recovered from c_screfc.cpp: screfc_procedural_mist at 0x2c7060, 7152 bytes.
// fable clean C

// Recovered from c_screfc.cpp: screfc_procedural_mist at 0x2c7060, 7152 bytes.
// Procedural mist. Uploads a 64x32 random grey tile, sums `octaves` scaled
// copies of it into a w x h work texture (w = h = 128 << detail), colours it
// through a CLUT built from the colour/alpha keys, and draws it twice over
// the screen (offset[2] and offset[3]) scrolled by the wind and the camera
// movement since the last frame. pkt_* are the inline GIF packet helpers.

#ifndef RECOVERED_SCREFC_PROCEDURAL_MIST_CPP
#define RECOVERED_SCREFC_PROCEDURAL_MIST_CPP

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

class SCREFC_PROCEDURAL_MIST : public SCREFC_HDR {
public:
    unsigned int type;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[10];
    unsigned int octaves;
    float freq_h;
    float freq_v;
    float velocity;
    unsigned int detail;
    float zoom;
    unsigned int seed;
    int wind_pitch;
    float wind_power;
    int ___DATA_END___;
    float offset[4];
    float wind[4];
    float old[4];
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
    void screfc_procedural_mist(SCREFC_PROCEDURAL_MIST *pWk);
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

void classSCREFC::screfc_procedural_mist(SCREFC_PROCEDURAL_MIST *pWk)
{
    unsigned int i;
    unsigned int w;
    unsigned int h;

    pkt_open(0, 1, 0xe);
    pWk->wind[0] = SinF(DEG2RAD(pWk->wind_pitch));
    pWk->wind[2] = CosF(DEG2RAD(pWk->wind_pitch));
    pWk->wind[1] = 0.0f;
    sceVu0ScaleVector(pWk->wind, pWk->wind, pWk->wind_power);
    pWk->wind[3] = 0.0f;
    DAT_00544840.init(pWk->seed);
    w = 128 << pWk->detail;
    h = 128 << pWk->detail;
    pkt_open(0, 1, 0xe);
    pkt_ad(0x11500UL << 32, 80);
    pkt_ad(0, 81);
    pkt_ad(64 | 32UL << 32, 82);
    pkt_ad(0, 83);
    pkt_open(2, 1, 1);
    for (i = 0; i < 512; i++) {
        ((unsigned int *)pkt.pCur)[0] = rand_gray(&DAT_00544840);
        ((unsigned int *)pkt.pCur)[1] = rand_gray(&DAT_00544840);
        ((unsigned int *)pkt.pCur)[2] = rand_gray(&DAT_00544840);
        ((unsigned int *)pkt.pCur)[3] = rand_gray(&DAT_00544840);
        pkt.pCur += 16;
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
    pkt_ad(0x1f0003ff, 9);
    pkt_ad(0x00df000001ff0000UL, 65);
    pkt_ad(128UL << 32, 59);
    pkt_ad(0x30000, 72);
    pkt_ad((u_long)(w >> 6) << 16 | 120, 77);
    pkt_ad((u_long)mClut_adr << 37 | 0x2000000d58005500UL, 7);
    pkt_ad(96, 21);
    pkt_ad(0x310000b0 | 1UL << 32, 79);
    pkt_ad(0, 63);
    {
        sceVu0FMATRIX imat;
        sceVu0FVECTOR w;
        sceVu0FVECTOR v;
        sceVu0FVECTOR vv = { 0.0f, 0.0f, 1.0f, 1.0f };
        float aq;

        sceVu0ApplyMatrix(v, DAT_004d39b0, pWk->old);
        sceVu0ApplyMatrix(w, DAT_004d39b0, pWk->wind);
        sceVu0InversMatrix(imat, DAT_004d39b0);
        sceVu0ApplyMatrix(pWk->old, imat, vv);
        if (Vu0_vector_length(v) < 1.0f) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
        }
        if (pWk->attr & 0x10) {
            w[0] = 0.0f;
            w[1] = 0.0f;
            w[2] = 0.0f;
            w[3] = 0.0f;
        }
        aq = 0.003f * v[2] * pWk->velocity + 0.003f * w[2];
        pWk->offset[0] -= 0.0003f * v[0] * pWk->velocity + 0.0003f * w[0];
        pWk->offset[1] -= 0.0003f * v[1] * pWk->velocity + 0.0003f * w[1];
        pWk->offset[2] -= aq;
        pWk->offset[3] -= aq;
        pWk->offset[0] = 6.1035156e-05f * (float)((int)(16384.0f * pWk->offset[0]) & 0x3fff);
        pWk->offset[1] = 6.1035156e-05f * (float)((int)(16384.0f * pWk->offset[1]) & 0x3fff);
        pWk->offset[2] = 6.1035156e-05f * (float)((int)(16384.0f * pWk->offset[2]) & 0x3fff);
        pWk->offset[3] = 6.1035156e-05f * (float)((int)(16384.0f * pWk->offset[3]) & 0x3fff);
    }
    for (unsigned int i = 1; i <= pWk->octaves; i++) {
        float fq;
        float os;
        float ot;
        float fs;
        float ft;
        unsigned int j;

        pkt_ad((u_long)(128 >> i) << 32 | 104, 67);
        if (i == 1) {
            pkt_ad(534, 0);
        } else {
            pkt_ad(598, 0);
        }
        fq = (float)i;
        fs = pWk->freq_h * fq;
        ft = pWk->freq_v * fq;
        os = pWk->offset[0];
        ot = pWk->offset[1];
        for (j = 0; j < w >> 6; j++) {
            pkt_ad((u_long)(h - 1) << 48 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16), 65);
            pkt_mark();
            pkt_st(os * fq, ot * fq);
            pkt_ad(0x3f80000080808080UL, 1);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_mark();
            pkt_st(fs + os * fq, ft + ot * fq);
            pkt_ad(0x3f80000080808080UL, 1);
            pkt_ad((u_long)((w + 1792) << 4) | (u_long)((h + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
        }
    }
    pkt_ad(0, 63);
    pkt_ad(0x310000b0 | 1UL << 32, 79);
    pkt_ad(0x30000, 72);
    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad((u_long)(w - 1) << 14 | 10 | (u_long)(h * 2) << 34, 9);
    pkt_ad((u_long)(w >> 6) << 14 | 0x200f00 | (u_long)calc_2n(w) << 26 | (u_long)calc_2n(h * 2) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad((u_long)(w >> 6) << 16 | 0x2000078, 77);
    pkt_ad(790, 0);
    {
        unsigned int j;

        for (j = 0; j < 8; j++) {
            pkt_ad((u_long)(h * 2) << 48 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16), 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007080UL, 13);
            pkt_ad((u_long)((w << 4) + 9) | (u_long)((h * 2 << 4) + 9) << 16, 3);
            pkt_ad((u_long)((w + 1800) << 4) | (u_long)((h * 2 + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
        }
    }
    pkt_ad(0, 63);
    make_clut((unsigned int *)0x70000000, pWk->color, pWk->color_t, pWk->color_num, pWk->alpha, pWk->alpha_t, pWk->alpha_num);
    trans_clut(mClut_adr, (unsigned int *)0x70000000);
    {
        int au;
        int av;

        au = (int)(16.0f * (512.0f * pWk->offset[2]) * pWk->zoom);
        av = (int)(16.0f * (224.0f * pWk->offset[2]) * pWk->zoom);
        pkt_ad(128UL << 32, 59);
        pkt_ad((u_long)(w >> 6) << 14 | 0x1b00f00 | (u_long)calc_2n(w) << 26 | (u_long)calc_2n(h) << 30 | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0xff00000000080000UL, 77);
        pkt_ad(96, 21);
        pkt_ad(0, 9);
        if (pWk->type == 0) {
            pkt_ad(68 | 128UL << 32, 67);
        }
        if (pWk->type == 1) {
            pkt_ad(72 | 128UL << 32, 67);
        }
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        pkt_mark_ad((long)(int)(128.0f * FUN_0011f6b0(3.14159274f * pWk->offset[2])) << 24 | 0x808080, 1);
        for (unsigned int j = 0; j < mEnv.scissor_r >> 6; j++) {
            pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
            pkt_ad(0x80008, 3);
            pkt_mark();
            pkt_ad((long)(0x7000 - au) | (long)(0x7900 - av) << 16 | 64UL << 32, 13);
            pkt_ad((u_long)((w << 4) + 9) | (u_long)((h << 4) + 9) << 16, 3);
            pkt_mark();
            pkt_ad((long)(au + 0x9000) | (long)(av + 0x8700) << 16 | 64UL << 32, 5);
        }
        au = (int)(16.0f * (512.0f * pWk->offset[3]) * pWk->zoom);
        av = (int)(16.0f * (224.0f * pWk->offset[3]) * pWk->zoom);
        pkt_ad(854, 0);
        pkt_ad(SCIS, 9);
        pkt_mark_ad((long)(int)(128.0f * FUN_0011f6b0(3.14159274f * pWk->offset[3])) << 24 | 0x808080, 1);
        for (unsigned int j = 0; j < mEnv.scissor_r >> 6; j++) {
            pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
            pkt_ad(0x480008 | 64UL << 32, 3);
            pkt_mark();
            pkt_ad((long)(0x7000 - au) | (long)(0x7900 - av) << 16 | 64UL << 32, 13);
            pkt_ad((u_long)((w << 4) + 0x400009) | (u_long)((h << 4) + 0x400009) << 16, 3);
            pkt_mark();
            pkt_ad((long)(au + 0x9000) | (long)(av + 0x8700) << 16 | 64UL << 32, 5);
        }
    }
}

#endif

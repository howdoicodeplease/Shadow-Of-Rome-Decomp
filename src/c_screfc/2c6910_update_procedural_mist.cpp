// Recovered from c_screfc.cpp: update_procedural_mist at 0x2c6910, 1860 bytes.
// classSCREFC::update_procedural_mist, clean C; C++ for-scope j, au/av declared mid-block

// Recovered from c_screfc.cpp: update_procedural_mist at 0x2c6910, 1860 bytes.
// small: clean C

#ifndef RECOVERED_UPDATE_PROCEDURAL_MIST_CPP
#define RECOVERED_UPDATE_PROCEDURAL_MIST_CPP

#include "include/vu0.h"

typedef unsigned long u_long;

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

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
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
    unsigned char pad0000[0x7840];
    SCREFC_MODULE *pModule;     // +0x7840
    unsigned char pad7844[0x78b4 - 0x7844];
    SCREFC_ENV mEnv;            // +0x78b4

    u_long *pkt_get();
    void pkt_add(u_long data, u_long reg);
    void update_procedural_mist(SCREFC_PROCEDURAL_MIST *pWk);
};

extern float DAT_0053e840[4096];
extern float DAT_004d39b0[4][4];
extern "C" float Vu0_vector_length(float *);

static inline int f2i(float f)
{
    union { float f; int i; } u;

    u.f = 12582912.0f + f;
    return u.i;
}

static inline float SinF(float r)
{
    return DAT_0053e840[f2i(651.8986f * r) & 0xfff];
}

inline u_long *classSCREFC::pkt_get()
{
    return (u_long *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16);
}

inline void classSCREFC::pkt_add(u_long data, u_long reg)
{
    u_long *p = pkt_get();
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_procedural_mist(SCREFC_PROCEDURAL_MIST *pWk)
{
    sceVu0FMATRIX imat;
    sceVu0FVECTOR w;
    sceVu0FVECTOR v;
    sceVu0FVECTOR vv = { 0.0f, 0.0f, 1.0f, 1.0f };
    float aq;
    unsigned int dw;
    unsigned int i;
    float fq;
    float s0;
    float t0;
    float s1;
    float t1;
    u_long *p;

    sceVu0ApplyMatrix(v, DAT_004d39b0, pWk->old);
    sceVu0ApplyMatrix(w, DAT_004d39b0, pWk->wind);
    sceVu0InversMatrix(imat, DAT_004d39b0);
    sceVu0ApplyMatrix(pWk->old, imat, vv);
    if (Vu0_vector_length(v) < 2.0f) {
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
    aq = 0.003f * w[2] + 0.003f * v[2] * pWk->velocity;
    pWk->offset[0] -= 0.0003f * w[0] + 0.0003f * v[0] * pWk->velocity;
    pWk->offset[1] -= 0.0003f * v[1] * pWk->velocity + 0.0003f * w[1];
    pWk->offset[2] -= aq;
    pWk->offset[3] = pWk->offset[2] + 0.5f;
    for (i = 0; i < 4; i++) {
        pWk->offset[i] = (float)((int)(pWk->offset[i] * 16384.0f) & 0x3fff) * (1.0f / 16384.0f);
    }
    dw = 128 << pWk->detail;
    for (i = 1; i <= pWk->octaves; i++) {
        fq = (float)i;
        s0 = pWk->offset[0] * fq;
        t0 = pWk->offset[1] * fq;
        s1 = fq * (pWk->offset[0] + pWk->freq_h);
        t1 = fq * (pWk->offset[1] + pWk->freq_v);
        for (unsigned int j = 0; j < dw >> 6; j++) {
            p = pkt_get();
            ((float *)p)[0] = s0;
            ((float *)p)[1] = t0;
            p[1] = 2;
            p = pkt_get();
            ((float *)p)[0] = s1;
            ((float *)p)[1] = t1;
            p[1] = 2;
        }
    }
    int au;
    int av;
    au = (int)(pWk->offset[2] * 512.0f * 16.0f * pWk->zoom);
    av = (int)(pWk->offset[2] * 224.0f * 16.0f * pWk->zoom);
    pkt_add((long)(int)(128.0f * SinF(3.14159274f * pWk->offset[2])) << 24 | 0x808080, 1);
    for (unsigned int j = 0; j < mEnv.scissor_r >> 6; j++) {
        p = pkt_get();
        p[0] = (long)(0x7000 - au) | (long)(0x7900 - av) << 16 | 0x4000000000UL;
        p[1] = 13;
        p = pkt_get();
        p[0] = (long)(au + 0x9000) | (long)(av + 0x8700) << 16 | 0x4000000000UL;
        p[1] = 5;
    }
    au = (int)(pWk->offset[3] * 512.0f * 16.0f * pWk->zoom);
    av = (int)(pWk->offset[3] * 224.0f * 16.0f * pWk->zoom);
    pkt_add((long)(int)(128.0f * SinF(3.14159274f * pWk->offset[3])) << 24 | 0x808080, 1);
    for (unsigned int j = 0; j < mEnv.scissor_r >> 6; j++) {
        p = pkt_get();
        p[0] = (long)(0x7000 - au) | (long)(0x7900 - av) << 16 | 0xffffffff00000000UL;
        p[1] = 13;
        p = pkt_get();
        p[0] = (long)(au + 0x9000) | (long)(av + 0x8700) << 16 | 0xffffffff00000000UL;
        p[1] = 5;
    }
}

#endif

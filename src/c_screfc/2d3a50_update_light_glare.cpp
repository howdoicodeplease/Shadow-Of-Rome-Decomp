// Recovered from c_screfc.cpp: update_light_glare at 0x2d3a50, 1888 bytes.
// update_light_glare: sin of final vertex goes through a one-level-deeper inline wrapper (fixes union temp slot order)

// Recovered from c_screfc.cpp: classSCREFC::update_light_glare at 0x2d3a50, 1888 bytes.
// Per-frame update of the light glare module: projects the light, hides the
// effect when it is off screen, and rewrites the marked packets (the cover
// test sprite and the fan of glare vertices with its animated outline).

#ifndef RECOVERED_UPDATE_LIGHT_GLARE_CPP
#define RECOVERED_UPDATE_LIGHT_GLARE_CPP

#include "include/vu0.h"

typedef unsigned long u_long;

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

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

class classSCREFC {
public:
    unsigned char pad0000[0x7840];
    SCREFC_MODULE *pModule;     // +0x7840

    u_long *pkt_get();
    void pkt_add(u_long data, u_long reg);
    unsigned int calc_2n(int n);
    void update_light_glare(SCREFC_LIGHT_GLARE *pWk);
};

extern float DAT_004d39b0[4][4];
extern float DAT_0053e840[4096];
extern "C" int Vu0_rot_trans_pers_NClip(int *v0, float *v1, float *divw);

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

static inline float CosF(float r)
{
    return DAT_0053e840[(f2i(651.8986f * r) + 1024) & 0xfff];
}

static inline float SinF2(float r) { return SinF(r); }
#define XYZ(x, y, z) ((u_long)(int)(x) | (u_long)(int)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(int)(u) | (u_long)(int)(v) << 16)

void classSCREFC::update_light_glare(SCREFC_LIGHT_GLARE *pWk)
{
    sceVu0IVECTOR iv;
    sceVu0FVECTOR vpos;
    float q;
    unsigned int draw_flg;

    sceVu0ApplyMatrix(vpos, DAT_004d39b0, pWk->pos);
    draw_flg = Vu0_rot_trans_pers_NClip(iv, pWk->pos, &q);
    if (!draw_flg) {
        pWk->attr |= 0x800;
        return;
    }
    pWk->attr &= ~0x800;
    {
        unsigned int sw;
        unsigned int sh;
        int u1;
        int u2;
        int v1;
        int v2;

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

        pkt_add(XYZ(u1 + 28672, v1 + 30976, 0xffffffffUL), 13);
        pkt_add(XYZ(u2 + 28672, v2 + 30976, 0xffffffffUL), 5);
        pkt_add(XYZ(u1 + 28672, v1 + 30976, iv[2]), 13);
        pkt_add(XYZ(u2 + 28672, v2 + 30976, iv[2]), 5);
        pkt_add(UV(u1, v1), 3);
        pkt_add(UV(u2, v2), 3);
    }
    {
        int cx = iv[0] - 28672;
        int cy = iv[1] - 30976;
        float cxf = (float)cx / (16.0f * (float)(1 << calc_2n(512)));
        float cyf = (float)cy / (16.0f * (float)(1 << calc_2n(224)));
        float fdw = 512.0f;
        float fdh = (float)(1 << calc_2n(224));
        float scale = pWk->scale * q;

        if (1792.0f + fdw * (cxf - scale) < 0.0f || 1936.0f + fdh * (cyf - scale) < 0.0f ||
            1792.0f + fdw * (cxf + scale) > 4096.0f || 1936.0f + fdh * (cyf + scale) > 4096.0f) {
            pWk->attr |= 0x800;
            return;
        }

        float a = 0.05f;
        float aa = 6.2831855f / (float)pWk->detail;
        float mm;

        if (!(pWk->attr & 0x10)) {
            pWk->angle += pWk->speed;
        }

        pkt_add((long)(int)(16.0f * (1792.0f + cxf * fdw)) | (long)(int)(16.0f * (1936.0f + cyf * fdh)) << 16 | 0xffffffffUL << 32, 13);

        float ss;
        for (unsigned int i = 0; i <= pWk->detail; i++, a += aa) {
            ss = scale * (1.0f - pWk->fluctuate * SinF(pWk->shape1 * ((pWk->angle + a) * CosF(7.0f * a * pWk->shape2))));
            if (i == 0) {
                mm = ss;
            }
            if (i == pWk->detail) {
                ss = mm;
            }
            float sn = SinF2(a); float cs = CosF(a); pkt_add((long)(int)(16.0f * (1792.0f + fdw * (cxf + ss * cs))) | (long)(int)(16.0f * (1936.0f + fdh * (cyf + ss * sn))) << 16 | 0xffffffffUL << 32, 5);
        }
    }
}

#endif

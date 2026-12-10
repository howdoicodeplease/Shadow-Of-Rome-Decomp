// Recovered from c_screfc.cpp: update_lens_flare at 0x2d1830, 1944 bytes.
// classSCREFC::update_lens_flare, clean C, from the screfc_lens_flare sibling

// Recovered from c_screfc.cpp: update_lens_flare at 0x2d1830, 1944 bytes.
// small: clean C

#ifndef RECOVERED_UPDATE_LENS_FLARE_CPP
#define RECOVERED_UPDATE_LENS_FLARE_CPP

#include "include/vu0.h"

typedef unsigned long u_long;

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class MAP {
public:
    unsigned char alpha;
    unsigned char locate;
    unsigned char shape;
    unsigned char scale;
};

class SHAPE {
public:
    unsigned int color[4];
    unsigned char radius[4];
    unsigned char detail;
    unsigned char aspect;
    unsigned short reserve2;
};

class SCREFC_LENS_FLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned char cover[8];
    unsigned char cover_t[8];
    unsigned int cover_num;
    unsigned int cover_scale;
    unsigned int flare_num;
    MAP map[32];
    SHAPE shape[10];
    int ___DATA_END___;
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
    unsigned char pad7844[0x7900 - 0x7844];
    signed char mSinTbl[256];   // +0x7900

    u_long *pkt_get();
    void pkt_add(u_long data, u_long reg);
    void update_lens_flare(SCREFC_LENS_FLARE *pWk);
};

extern float DAT_004d39b0[4][4];
extern "C" int Vu0_rot_trans_pers_NClip(int *v0, float *v1, float *divw);
extern "C" void *memcpy(void *, const void *, unsigned int);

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

#define XYZ(x, y, z) ((u_long)(int)(x) | (u_long)(int)(y) << 16 | (u_long)(z) << 32)
#define UV(u, v) ((u_long)(int)(u) | (u_long)(int)(v) << 16)

void classSCREFC::update_lens_flare(SCREFC_LENS_FLARE *pWk)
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
        sceVu0FVECTOR zpos = { 0.0f, 0.0f, 1.0f, 0.0f };
        float dot;
        unsigned int sw;
        unsigned int sh;
        int u1;
        int u2;
        int v1;
        int v2;

        sceVu0Normalize(vpos, vpos);
        dot = sceVu0InnerProduct(vpos, zpos);
        if (dot < 0.0f) {
            dot = 0.0f;
        }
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
        pkt_add((u_long)(int)(255.0f * dot) << 32, 59);
        pkt_add(UV(u1, v1), 3);
        pkt_add(UV(u2, v2), 3);
    }
    {
        float dx;
        float dy;
        signed char *stbl;

        dx = (float)(4096 - (iv[0] - 28672));
        dy = (float)(1792 - (iv[1] - 30976));
        stbl = (signed char *)0x70000000;
        memcpy(stbl, mSinTbl, 256);
        for (unsigned int k = 0; k < pWk->flare_num; k++) {
            MAP *pmap = &pWk->map[k];
            SHAPE *pshape = &pWk->shape[pmap->shape];
            float lc = ((float)(unsigned int)pmap->locate - 32.0f) * (1.0f / 112.0f);
            int lx = iv[0] + (int)(dx * lc);
            int ly = iv[1] + (int)(dy * lc);
            int sx = (pmap->scale * 8192) >> 9;
            int sy = (pmap->scale * 3584) >> 9;
            int aa = 0xffff / pshape->detail;

            if (lx + sx < 0 || ly + sy < 0 || lx - sx > 0x9000 || ly - sy > 0x8700) {
                pkt_add(0x10000, 72);
                pkt_get();
            } else {
                QWORD *pPd;

                pkt_add(0x30000, 72);
                pPd = (QWORD *)pkt_get();
                for (unsigned int j = 0; j < 3; j++) {
                    int r0 = pshape->radius[j];
                    int r1 = pshape->radius[j + 1];

                    if (r0 != r1) {
                        int dx0 = (sx * r0) >> 8;
                        int dx1 = (sx * r1) >> 8;
                        int dy0 = (sy * r0) >> 8;
                        int dy1 = (sy * r1) >> 8;

                        for (int i = 0, ai = 0; i < pshape->detail; i++, ai += aa) {
                            int a = ai >> 8;
                            int c = stbl[(a + 64) & 0xff];
                            int s = stbl[a];
                            pPd[0].I64[1] = UV(lx + ((c * dx0) >> 7), ly + ((s * dy0) >> 7));
                            pPd[1].I64[1] = UV(lx + ((c * dx1) >> 7), ly + ((s * dy1) >> 7));
                            pPd += 2;
                        }
                        int c = stbl[64];
                        int s = stbl[0];
                        pPd[0].I64[1] = UV(lx + ((c * dx0) >> 7), ly + ((s * dy0) >> 7));
                        pPd[1].I64[1] = UV(lx + ((c * dx1) >> 7), ly + ((s * dy1) >> 7));
                        pPd += 2;
                    }
                }
            }
        }
    }
}

#endif

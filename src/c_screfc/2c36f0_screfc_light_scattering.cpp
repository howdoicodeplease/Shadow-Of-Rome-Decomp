// Recovered from c_screfc.cpp: screfc_light_scattering at 0x2c36f0, 7264 bytes.

// Recovered from c_screfc.cpp: screfc_light_scattering at 0x2c36f0, 7264 bytes.
// Atmospheric light scattering. Builds per-depth extinction CLUTs from the
// rayleigh/mei coefficients (one pass per colour channel that differs),
// then the in-scatter colour table and a 9x8 grid of view normals against
// the sun direction, and draws the grid as gouraud strips over the screen.
// pkt_* are the inline GIF packet helpers; za_tbp picks the Z/alpha page.

#ifndef RECOVERED_SCREFC_LIGHT_SCATTERING_CPP
#define RECOVERED_SCREFC_LIGHT_SCATTERING_CPP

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

class SCREFC_LIGHT_SCATTERING : public SCREFC_HDR {
public:
    int pitch;
    int head;
    unsigned int rayleigh;
    unsigned int mei;
    unsigned int sun;
    float g;
    unsigned int level;
    int ___DATA_END___;
};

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
    unsigned int calc_2n(int n);
    unsigned int za_tbp();
    void pkt_rgba(u_long128 c);
    void pkt_uv(int u, int v);
    void pkt_xyz(int x, int y);
    void pkt_xyz_adc(int x, int y);
    void screfc_light_scattering(SCREFC_LIGHT_SCATTERING *pWk);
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

void classSCREFC::screfc_light_scattering(SCREFC_LIGHT_SCATTERING *pWk)
{
    pkt_open(0, 1, 0xe);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(0, 21);
    pkt_ad(137 | (128UL << 32), 67);

    sceVu0FVECTOR ray = {0};
    ray[0] = (float)(255 - (pWk->rayleigh & 0xff));
    ray[1] = (float)(255 - (pWk->rayleigh >> 8 & 0xff));
    ray[2] = (float)(255 - (pWk->rayleigh >> 16 & 0xff));
    sceVu0FVECTOR mei = {0};
    mei[0] = (float)(255 - (pWk->mei & 0xff));
    mei[1] = (float)(255 - (pWk->mei >> 8 & 0xff));
    mei[2] = (float)(255 - (pWk->mei >> 16 & 0xff));
    sceVu0ScaleVector(ray, ray, 0.0625f);
    sceVu0ScaleVector(mei, mei, 0.0625f);
    sceVu0MulVector(ray, ray, ray);
    sceVu0MulVector(ray, ray, ray);
    sceVu0MulVector(mei, mei, mei);
    sceVu0MulVector(mei, mei, mei);
    ray[0] = 1.0f / ray[0];
    ray[1] = 1.0f / ray[1];
    ray[2] = 1.0f / ray[2];
    mei[0] = 1.0f / mei[0];
    mei[1] = 1.0f / mei[1];
    mei[2] = 1.0f / mei[2];
    sceVu0FVECTOR ray_mei;
    sceVu0AddVector(ray_mei, ray, mei);

    unsigned int *pClut = (unsigned int *)0x70000000;
    {
        unsigned int i;
        for (i = 0; i < mEnv.za_level << 5; i++) {
            float dist = zbuf_to_z(i);
            unsigned int fr = (pWk->level >> 24) + (unsigned int)(128.0f * FUN_0011f858(-ray_mei[0] * dist));
            unsigned int fg = (pWk->level >> 24) + (unsigned int)(128.0f * FUN_0011f858(-ray_mei[1] * dist));
            unsigned int fb = (pWk->level >> 24) + (unsigned int)(128.0f * FUN_0011f858(-ray_mei[2] * dist));
            if (fr > 128) {
                fr = 128;
            }
            if (fg > 128) {
                fg = 128;
            }
            if (fb > 128) {
                fb = 128;
            }
            pClut[i] = fr + (fg << 8) + (fb << 16);
        }
    }
    {
        unsigned int i;
        for (i = 250; i < 256; i++) {
            pClut[i] = pClut[249];
        }
    }
    unsigned int *clut_r = (unsigned int *)0x70000400;
    unsigned int *clut_g = (unsigned int *)0x70000800;
    unsigned int *clut_b = (unsigned int *)0x70000c00;
    {
        unsigned int i;
        for (i = 0; i < mEnv.za_level << 5; i++) {
            clut_r[i] = (pClut[i] & 0xff) << 24;
            clut_g[i] = (pClut[i] >> 8 & 0xff) << 24;
            clut_b[i] = (pClut[i] >> 16 & 0xff) << 24;
        }
    }
    unsigned int modulate_r = 1;
    unsigned int modulate_g = 1;
    unsigned int modulate_b = 1;
    unsigned int mask_r = 0xffffff00;
    unsigned int mask_g = 0xffff00ff;
    unsigned int mask_b = 0xff00ffff;
    if (ray_mei[0] == ray_mei[1]) {
        modulate_g = 0;
        mask_r &= mask_g;
    }
    if (ray_mei[0] == ray_mei[2]) {
        modulate_b = 0;
        mask_r &= mask_b;
    }
    if (ray_mei[1] == ray_mei[2]) {
        modulate_b = 0;
        mask_g &= mask_b;
    }
    if (modulate_r) {
        trans_clut(mClut_adr, clut_r);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | ((u_long)za_tbp() | 0x1b20000)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad((u_long)mask_r << 32 | 0x80000, 77);
        pkt_ad(854, 0);
        pkt_ad(0, 21);
        {
            unsigned int j;
            for (j = 0; j < mEnv.scissor_r >> 6; j++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0xe092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
    }
    if (modulate_g) {
        trans_clut(mClut_adr, clut_g);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | ((u_long)za_tbp() | 0x1b20000)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad((u_long)mask_g << 32 | 0x80000, 77);
        pkt_ad(854, 0);
        pkt_ad(0, 21);
        {
            unsigned int j;
            for (j = 0; j < mEnv.scissor_r >> 6; j++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0xe092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
    }
    if (modulate_b) {
        trans_clut(mClut_adr, clut_b);
        pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | ((u_long)za_tbp() | 0x1b20000)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad((u_long)mask_b << 32 | 0x80000, 77);
        pkt_ad(854, 0);
        pkt_ad(0, 21);
        {
            unsigned int j;
            for (j = 0; j < mEnv.scissor_r >> 6; j++) {
                pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16)), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0xe092009, 3);
                pkt_ad(0xffffffff87009000UL, 5);
            }
        }
    }
    {
        unsigned int i;
        for (i = 0; i < mEnv.za_level << 5; i++) {
            clut_r[i] = (0x80000080 - (clut_r[i] >> 24)) + ((128 - (clut_g[i] >> 24)) << 8) + ((128 - (clut_b[i] >> 24)) << 16);
        }
    }
    trans_clut(mClut_adr, clut_r);
    unsigned int dw = 512;
    unsigned int dh = 224;
    pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16)), 65);
    pkt_ad((u_long)(dw >> 6) << 16 | 0xff00000000000000UL, 77);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | ((u_long)za_tbp() | 0x1b20000)) | 4UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(860, 0);
    pkt_ad(104 | (128UL << 32), 67);
    pkt_ad(0, 21);
    pkt_open(0, 3, 0x531);

    sceVu0FVECTOR tdir;
    tdir[0] = SinF(DEG2RAD(pWk->pitch));
    tdir[2] = CosF(DEG2RAD(pWk->pitch));
    tdir[1] = FUN_0011f798(DEG2RAD(pWk->head)) * sqrtf(tdir[0] * tdir[0] + tdir[2] * tdir[2]);
    tdir[3] = 0.0f;
    sceVu0ApplyMatrix(tdir, DAT_004d39b0, tdir);
    sceVu0Normalize(tdir, tdir);
    float g = pWk->g;
    sceVu0FVECTOR sunv = {0};
    sunv[0] = (float)(pWk->sun & 0xff);
    sunv[1] = (float)(pWk->sun >> 8 & 0xff);
    sunv[2] = (float)(pWk->sun >> 16 & 0xff);
    unsigned char theta[10][10];
    {
        unsigned int i;
        for (i = 0; i < 256; i++) {
            float t = (float)i / 255.0f;
            sceVu0FVECTOR tray;
            sceVu0FVECTOR tmei;
            sceVu0FVECTOR tray_mei;
            sceVu0ScaleVector(tray, ray, 1.0f + t * t);
            sceVu0ScaleVector(tmei, mei, (1.0f - g) * (1.0f - g) / FUN_0011f870(1.0f + g * g - 2.0f * g * t, 1.5f));
            sceVu0AddVector(tray_mei, tray, tmei);
            sceVu0FVECTOR tm = {0};
            tm[0] = tray_mei[0] / ray_mei[0];
            tm[1] = tray_mei[1] / ray_mei[1];
            tm[2] = tray_mei[2] / ray_mei[2];
            sceVu0MulVector(tm, tm, sunv);
            sceVu0ClampVector(tm, tm, 0.0f, 255.0f);
            sceVu0IVECTOR c;
            sceVu0FTOI0Vector(c, tm);
            mTbl_ls_color[i] = *(u_long128 *)c;
        }
    }
    unsigned int p = 0;
    {
        int x;
        int y;
        for (x = 0; x < 9; x++) {
            for (y = 0; y < 8; y++) {
                sceVu0FVECTOR n;
                int t;
                n[0] = 0.7f * ((float)x - 4.0f);
                n[1] = 0.7f * ((float)y - 3.5f);
                n[2] = sqrtf(16.0f - n[0] * n[0] - n[1] * n[1]);
                sceVu0Normalize(n, n);
                sceVu0CopyVector(mTbl_ls_normal[p++], n);
                t = (int)(255.0f * sceVu0InnerProduct(n, tdir));
                if (t < 0) {
                    t = 0;
                }
                theta[x][y] = t;
            }
        }
    }
    {
        unsigned int x;
        unsigned int xx;
        unsigned int y;
        unsigned int yy;
        for (x = 0, xx = 0; x < dw; x += 64, xx++) {
            for (y = 0, yy = 0; y < dh; y += 32, yy++) {
                pkt_rgba(mTbl_ls_color[theta[xx][yy]]);
                pkt_uv(x * 16 + 8, y * 16 + 8);
                pkt_xyz_adc((x + 1792) << 4, (y + 1936) << 4);
                pkt_rgba(mTbl_ls_color[theta[xx + 1][yy]]);
                pkt_uv((x + 64) * 16 + 9, y * 16 + 8);
                pkt_xyz_adc((x + 1856) << 4, (y + 1936) << 4);
                pkt_rgba(mTbl_ls_color[theta[xx][yy + 1]]);
                pkt_uv(x * 16 + 8, (y + 32) * 16 + 9);
                pkt_xyz((x + 1792) << 4, (y + 1968) << 4);
                pkt_rgba(mTbl_ls_color[theta[xx + 1][yy + 1]]);
                pkt_uv((x + 64) * 16 + 9, (y + 32) * 16 + 9);
                pkt_xyz((x + 1856) << 4, (y + 1968) << 4);
            }
        }
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
}

#endif

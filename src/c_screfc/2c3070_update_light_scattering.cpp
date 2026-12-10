// Recovered from c_screfc.cpp: update_light_scattering at 0x2c3070, 1660 bytes.
// classSCREFC::update_light_scattering, clean C, inv3 loop inline + t&=~(t>>31)

#ifndef RECOVERED_UPDATE_LIGHT_SCATTERING_CPP
#define RECOVERED_UPDATE_LIGHT_SCATTERING_CPP

// classSCREFC::update_light_scattering at 0x2c3070, 1660 bytes.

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
    void pkt_set(u_long128 c);
    void update_light_scattering(SCREFC_LIGHT_SCATTERING *pWk);
};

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


static inline void inv3(float *v)
{
    int k;
    for (k = 0; k < 3; k++) {
        v[k] = 1.0f / v[k];
    }
}

inline void classSCREFC::pkt_set(u_long128 c)
{
    *(u_long128 *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16) = c;
}

void classSCREFC::update_light_scattering(SCREFC_LIGHT_SCATTERING *pWk)
{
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
    inv3(ray);
    inv3(mei);
    sceVu0FVECTOR ray_mei;
    sceVu0AddVector(ray_mei, ray, mei);

    sceVu0FVECTOR tdir;
    tdir[0] = SinF(DEG2RAD(pWk->pitch));
    tdir[2] = CosF(DEG2RAD(pWk->pitch));
    tdir[1] = FUN_0011f798(DEG2RAD(pWk->head)) * sqrtf(tdir[0] * tdir[0] + tdir[2] * tdir[2]);
    tdir[3] = 0.0f;
    sceVu0ApplyMatrix(tdir, DAT_004d39b0, tdir);
    sceVu0Normalize(tdir, tdir);
    sceVu0FVECTOR sunv = {0};
    sunv[0] = (float)(pWk->sun & 0xff);
    sunv[1] = (float)(pWk->sun >> 8 & 0xff);
    sunv[2] = (float)(pWk->sun >> 16 & 0xff);
    unsigned char theta[72];
    unsigned int i;
    int t;
    unsigned int x;
    unsigned char *ptheta;
    unsigned int y;
    unsigned int yy;
    ptheta = theta;
    for (i = 0; i < 72; i++) {
        t = (int)(255.0f * sceVu0InnerProduct(mTbl_ls_normal[i], tdir));
        t &= ~(t >> 31);
        theta[i] = t;
    }
    for (x = 0; x < 512; x += 64, ptheta += 8) {
        for (y = 0, yy = 0; y < 224; y += 32, yy++) {
            pkt_set(mTbl_ls_color[ptheta[yy]]);
            pkt_set(mTbl_ls_color[ptheta[yy + 8]]);
            pkt_set(mTbl_ls_color[ptheta[yy + 1]]);
            pkt_set(mTbl_ls_color[ptheta[yy + 9]]);
        }
    }
}

#endif

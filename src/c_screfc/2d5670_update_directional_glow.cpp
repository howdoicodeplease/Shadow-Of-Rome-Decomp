// Recovered from c_screfc.cpp: update_directional_glow at 0x2d5670, 1472 bytes.
// group 1: directional glow ST strip

#ifndef RECOVERED_UPDATE_DIRECTIONAL_GLOW_CPP
#define RECOVERED_UPDATE_DIRECTIONAL_GLOW_CPP

#include "include/vu0.h"

typedef unsigned long u_long;

struct SCREFC_DIRECTIONAL_GLOW {
    unsigned char _pad_0[0x24];
    unsigned int mLoop;            // +0x24
    unsigned int mShift;           // +0x28
    unsigned int mWidth;           // +0x2c
    int mHeight;                   // +0x30
    unsigned char mAlpha_rate;     // +0x34
    unsigned char mAlpha_base;     // +0x35
    unsigned char _pad_36[0x70 - 0x36];
    sceVu0FVECTOR mPos;            // +0x70
};

struct SCREFC_PKT_LIST {
    unsigned char _pad_0[8];
    unsigned char *mpBase;         // +0x08
    unsigned char _pad_c[2];
    unsigned short mCnt;           // +0x0e
    unsigned short mIdx[1];        // +0x10
};

class classSCREFC {
public:
    unsigned char pad0000[0x7840];
    SCREFC_PKT_LIST *mpList;       // +0x7840

    unsigned int calc_2n(int v);
    u_long *pkt_get();
    void pkt_add(u_long data, u_long reg);
    void update_directional_glow(SCREFC_DIRECTIONAL_GLOW *pWk);
};

extern float DAT_004d39b0[4][4];
extern "C" float sqrtf(float);

inline u_long *classSCREFC::pkt_get()
{
    return (u_long *)(mpList->mpBase + mpList->mIdx[mpList->mCnt++] * 16);
}

inline void classSCREFC::pkt_add(u_long data, u_long reg)
{
    u_long *p = pkt_get();
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_directional_glow(SCREFC_DIRECTIONAL_GLOW *pWk)
{
    sceVu0FVECTOR dir;
    float dot;
    float dx;
    float st;
    float sb;
    float sl;
    float sr;
    unsigned int lv;
    unsigned int flip;
    unsigned int dw;
    unsigned int dh;
    float mh;
    float os;
    float ot;
    float s2;
    float t2;
    float s1;
    float t1;
    unsigned int i;
    unsigned int j;
    u_long *p;

    sceVu0ApplyMatrix(dir, DAT_004d39b0, pWk->mPos);
    sceVu0Normalize(dir, dir);
    sceVu0FVECTOR eye = { 0.0f, 0.0f, 1.0f, 0.0f };
    sceVu0FVECTOR d2;
    dot = sceVu0InnerProduct(eye, dir);
    sceVu0CopyVector(d2, dir);
    d2[1] = 0.0f;
    sceVu0Normalize(d2, d2);
    dx = sceVu0InnerProduct(d2, eye) * sqrtf(dir[0] * dir[0] + dir[2] * dir[2]);
    st = (dir[1] * (float)pWk->mWidth + (float)pWk->mHeight * dot) / 5000.0f;
    sb = (dir[1] * (float)pWk->mWidth - (float)pWk->mHeight * dot) / 5000.0f;
    sl = (dir[0] * (float)pWk->mWidth + (float)pWk->mHeight * dx) / 5000.0f;
    sr = (dir[0] * (float)pWk->mWidth - (float)pWk->mHeight * dx) / 5000.0f;
    if (dot < 0.0f) {
        dot = 0.0f;
    }
    lv = pWk->mAlpha_base + (unsigned int)(dot * (float)pWk->mAlpha_rate);
    if (lv > 255) {
        lv = 255;
    }
    dw = 512 >> (pWk->mShift + 1);
    dh = 224 >> (pWk->mShift + 1);
    flip = 0;
    mh = 224.0f / (float)(1 << calc_2n(224));
    os = 1.0f / (float)dw;
    ot = 1.0f / (float)dh * mh;
    s1 = sl + os;
    s2 = 1.0f + sr;
    t2 = mh + sb * mh;
    t1 = st + ot;
    for (i = 0; i < pWk->mLoop; i++, flip ^= 1) {
        if (flip) {
            for (j = 0; j < dw >> 5; j++) {
                p = pkt_get();
                ((float *)p)[0] = s1;
                ((float *)p)[1] = t1;
                p[1] = 2;
                p = pkt_get();
                ((float *)p)[0] = s2 + os;
                ((float *)p)[1] = t2 + ot;
                p[1] = 2;
            }
        } else {
            for (j = 0; j < dw >> 5; j++) {
                p = pkt_get();
                ((float *)p)[0] = sl;
                ((float *)p)[1] = st;
                p[1] = 2;
                p = pkt_get();
                ((float *)p)[0] = s2;
                ((float *)p)[1] = t2;
                p[1] = 2;
            }
        }
    }
    pkt_add(((u_long)lv << 32) | 0x68, 0x43);
}

#endif

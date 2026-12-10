// Recovered from c_scene.cpp: gm_update at 0x14d590, 424 bytes.

// Recovered from c_scene.cpp: classSCENE::gm_update at 0x14d590, 424 bytes.
// Copies the scene's view matrices and fog value into the current
// double-buffer's VU packet, mirrors the world-screen matrix into scratch
// memory (uncached), and queues the packet on the display list.
//
// No DWARF layout exists for classSCENE; the member names below describe
// how this function uses each field.

#ifndef RECOVERED_GM_UPDATE_CPP
#define RECOVERED_GM_UPDATE_CPP

#include "include/vu0.h"

class classDISPLAY_LIST {
public:
    void entry(void *pStart, void *pEnd, unsigned int depth);
};

struct SCENE_GM_PACKET {
    unsigned char mTag[0x20];
    sceVu0FMATRIX mWs;              // +0x20
    sceVu0FMATRIX mWv;              // +0x60
    sceVu0FMATRIX mVs;              // +0xa0
    sceVu0FMATRIX mLs;              // +0xe0
    unsigned char _pad_120[0x1c];
    float mFog;                     // +0x13c
    unsigned char mEnd[0x10];       // +0x140
};

class classSCENE {
public:
    SCENE_GM_PACKET mGm_pkt[2];     // +0x0
    sceVu0FMATRIX mWs;              // +0x2a0
    sceVu0FMATRIX mWsc;             // +0x2e0
    sceVu0FMATRIX mWv;              // +0x320
    unsigned char _pad_360[0x80];
    sceVu0FMATRIX mVs;              // +0x3e0
    sceVu0FMATRIX mLs;              // +0x420
    unsigned char _pad_460[0x10da8];
    float mFog;                     // +0x11208

    void gm_update(void);
};

extern unsigned char DAT_004ea14a;
extern classDISPLAY_LIST DAT_004ec4f0;
extern float DAT_004e4840[4][4];

#define UNCACHED(p) ((float (*)[4])((unsigned int)(p) | 0x30000000))

void classSCENE::gm_update(void)
{
    unsigned int wb_id = DAT_004ea14a;

    sceVu0CopyMatrix(mGm_pkt[wb_id].mWs, mWs);
    sceVu0CopyMatrix(mGm_pkt[wb_id].mWv, mWv);
    sceVu0CopyMatrix(mGm_pkt[wb_id].mVs, mVs);
    sceVu0CopyMatrix(mGm_pkt[wb_id].mLs, mLs);
    mGm_pkt[wb_id].mFog = mFog;
    sceVu0CopyMatrix(UNCACHED(DAT_004e4840), mWsc);
    DAT_004ec4f0.entry(&mGm_pkt[wb_id], mGm_pkt[wb_id].mEnd, 0);
}

#endif

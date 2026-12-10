// Recovered from c_scene.cpp: init at 0x14d750, 500 bytes.

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_scene.cpp: classSCENE::init at 0x14d750, 500 bytes.
// Resets the scene: near/far clip, fog parameters, the two double-buffered
// GS register packets (giftag, fog and register setup with fog 1.0), the
// view and light matrices (identity), the fog colour, and the model system.

#include "include/vu0.h"

class classMD_SYS {
public:
    void init(void);
};

struct SCENE_GM_PACKET {
    unsigned long mTag;             // +0x0
    unsigned int mTag2;             // +0x8
    unsigned int mTag3;             // +0xc
    unsigned int mReg0;             // +0x10
    unsigned int mReg1;             // +0x14
    unsigned int mReg2;             // +0x18
    unsigned int mReg3;             // +0x1c
    sceVu0FMATRIX mWs;              // +0x20
    sceVu0FMATRIX mWv;              // +0x60
    sceVu0FMATRIX mVs;              // +0xa0
    sceVu0FMATRIX mLs;              // +0xe0
    unsigned int mFog_tag0;         // +0x120
    unsigned int mFog_tag1;         // +0x124
    unsigned int mFog_tag2;         // +0x128
    unsigned int mFog_tag3;         // +0x12c
    float mFog_x;                   // +0x130
    float mFog_y;                   // +0x134
    float mFog_z;                   // +0x138
    float mFog;                     // +0x13c
    unsigned long mEnd;             // +0x140
    unsigned int mEnd2;             // +0x148
    unsigned int mEnd3;             // +0x14c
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
    unsigned char _pad_460[0x80];
    sceVu0FMATRIX mUnit;            // +0x4e0
    unsigned char _pad_520[0x40];
    classMD_SYS mMd_sys;            // +0x560
    unsigned char _pad_561[0x10cab];
    int mWb_id;                     // +0x1120c
    float mNear;                    // +0x11210
    float mFar;                     // +0x11214
    unsigned int mFog_flag;         // +0x11218
    unsigned int mFog_col;          // +0x1121c
    unsigned char mFog_type;        // +0x11220
    unsigned char mFog_div;         // +0x11221
    unsigned char _pad_11222[2];
    float mFog_rate;                // +0x11224

    void init(void);
};

extern "C" void sceVu0UnitMatrix(float (*m)[4]);

void classSCENE::init(void)
{
    int wb_id;

    mNear = 2.0f;
    mFar = 655350.0f;
    mFog_type = 0;
    mFog_div = 1;
    mFog_rate = 1.0f / mFog_div;
    mWb_id = 1;
    for (wb_id = 0; wb_id < 2; wb_id++) {
        mGm_pkt[wb_id].mTag = 0x10000013;
        mGm_pkt[wb_id].mTag2 = 0;
        mGm_pkt[wb_id].mTag3 = 0;
        mGm_pkt[wb_id].mReg0 = 0x030001c6;
        mGm_pkt[wb_id].mReg1 = 0x02000114;
        mGm_pkt[wb_id].mReg2 = 0x040003ee;
        mGm_pkt[wb_id].mReg3 = 0x6c1003f0;
        mGm_pkt[wb_id].mFog_tag0 = 0;
        mGm_pkt[wb_id].mFog_tag1 = 0;
        mGm_pkt[wb_id].mFog_tag2 = 0;
        mGm_pkt[wb_id].mFog_tag3 = 0x6c0103ee;
        mGm_pkt[wb_id].mFog_x = 0.0f;
        mGm_pkt[wb_id].mFog_y = 0.0f;
        mGm_pkt[wb_id].mFog_z = 0.0f;
        mGm_pkt[wb_id].mFog = 1.0f;
        mGm_pkt[wb_id].mEnd = 0x70000000;
        mGm_pkt[wb_id].mEnd2 = 0;
        mGm_pkt[wb_id].mEnd3 = 0;
    }
    sceVu0UnitMatrix(mUnit);
    sceVu0CopyMatrix(mVs, mUnit);
    sceVu0CopyMatrix(mLs, mUnit);
    mFog_flag = 0;
    mFog_col = 0xffffff;
    mMd_sys.init();
}

#endif

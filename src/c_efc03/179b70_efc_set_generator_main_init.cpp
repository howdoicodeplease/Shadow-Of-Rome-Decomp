// Recovered from c_efc03.cpp: efc_set_generator_main_init at 0x179b70, 500 bytes.

#ifndef RECOVERED_EFC_SET_GENERATOR_MAIN_INIT_CPP
#define RECOVERED_EFC_SET_GENERATOR_MAIN_INIT_CPP

// Recovered from c_efc03.cpp: classEFC_SET_GENERATOR_MAIN::efc_set_generator_main_init at 0x179b70, 500 bytes.
// Sets up a generator from its data: flags, alpha mode, CLUT, colour
// animation, size, depth offset, vertex data and the starting pattern. Trail
// types (5, 6, 9, 10) take the distance-cull flag and trail length; texture
// types (8, 10) pick their texture entry (from the data, the effect's own
// bank or the shared bank). Copies the start offset.

#include "include/vu0.h"

struct EFC_TEX_ENTRY {
    unsigned char mData[8];
};

struct EFC_PARAM {
    unsigned char _pad_0[4];
    EFC_TEX_ENTRY *mpTex;           // +0x4
};

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[3];
    unsigned char mPat_bank;        // +0x3
    unsigned short mFlag;           // +0x4
    unsigned char mAlpha_type;      // +0x6
    unsigned char mClut_no;         // +0x7
    unsigned char _pad_8[4];
    unsigned char mPat_no;          // +0xc
    unsigned char _pad_d;
    unsigned char mClip_flag;       // +0xe
    unsigned char _pad_f;
    sceVu0FVECTOR mOfs;             // +0x10
    unsigned char _pad_20[4];
    unsigned int mRadius_angle;     // +0x24
    unsigned char _pad_28[2];
    short mZ_ofs;                   // +0x2a
    unsigned char mVtx_data;        // +0x2c
    unsigned char mTrail_len;       // +0x2d
    unsigned char _pad_2e[0x32];
    unsigned char mTex_no;          // +0x60
    unsigned char _pad_61[0xb];
    EFC_TEX_ENTRY *mpTex;           // +0x6c
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[3];
    unsigned char mProg_type;       // +0x3
    unsigned char _pad_4[0xc];
    unsigned short mStatus;         // +0x10
    unsigned char mAlpha_type;      // +0x12
    unsigned char mClut_no;         // +0x13
    unsigned char _pad_14[4];
    unsigned int *mpEfd;            // +0x18
    unsigned int *mpSeq;            // +0x1c
    unsigned char _pad_20[4];
    unsigned int mRadius_angle;     // +0x24
    short mZ_ofs;                   // +0x28
    unsigned char mFrame;           // +0x2a
    unsigned char _pad_2b[0x11];
    EFC_PARAM *mpParam;             // +0x3c
    unsigned char _pad_40[0xe];
    unsigned char mVtx_data;        // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x30];
    EFC_SET_DATA_GENERATOR *mpData; // +0x90
    unsigned char _pad_94[0xc];
    short mTrail_len;               // +0xa0
    unsigned char _pad_a2[6];
    short mTrail_cnt0;              // +0xa8
    short mTrail_cnt1;              // +0xaa
    EFC_TEX_ENTRY *mpTex;           // +0xac

    void get_color_animation(void);
    void efc_set_generator_main_init(EFC_SET_DATA_GENERATOR *pData);
};

extern EFC_TEX_ENTRY *DAT_004e74b8;
extern EFC_TEX_ENTRY *DAT_004e74c0;

void classEFC_SET_GENERATOR_MAIN::efc_set_generator_main_init(EFC_SET_DATA_GENERATOR *pData)
{
    mpData = pData;
    mStatus = pData->mFlag & ~6;
    mAlpha_type = pData->mAlpha_type;
    mClut_no = pData->mClut_no;
    get_color_animation();
    mRadius_angle = pData->mRadius_angle;
    mZ_ofs = pData->mZ_ofs;
    mVtx_data = pData->mVtx_data;
    mpSeq = &mpEfd[pData->mPat_no + mpEfd[pData->mPat_bank + 2]];
    mFrame = ((unsigned char *)mpSeq)[2];
    switch (mProg_type & 0xf) {
    case 5:
    case 6:
    case 9:
    case 10:
        if (pData->mClip_flag) {
            mStatus |= 0x400;
        }
        mTrail_len = (pData->mTrail_len + 1) << 5;
        mTrail_cnt1 = 0;
        mTrail_cnt0 = 0;
        break;
    }
    if ((mProg_type & 0xf) == 8 || (mProg_type & 0xf) == 10) {
        if ((mpTex = pData->mpTex) == 0) {
            if (mpParam != 0 && mpParam->mpTex != 0) {
                mpTex = (pData->mTex_no < 8) ? DAT_004e74b8 + pData->mTex_no
                                              : mpParam->mpTex + (pData->mTex_no - 8);
            }
            if (mpTex == 0) {
                mpTex = (pData->mTex_no < 8) ? DAT_004e74b8 + pData->mTex_no
                                              : DAT_004e74c0 + (pData->mTex_no - 8);
            }
        }
    }
    sceVu0CopyVector(mPos, pData->mOfs);
}

#endif

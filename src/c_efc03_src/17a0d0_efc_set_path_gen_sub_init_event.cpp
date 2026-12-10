// Recovered from c_efc03_src.cpp: efc_set_path_gen_sub_init_event at 0x17a0d0, 2380 bytes.
// efc path gen sub init (event)

#ifndef RECOVERED_EFC_SET_PATH_GEN_SUB_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_PATH_GEN_SUB_INIT_EVENT_CPP

// classEFC_SET_GENERATOR_SUB::efc_set_path_gen_sub_init_event at 0x17a0d0,
// 2380 bytes. The sub-generator twin of efc_set_path_mass_polygon_init:
// runs the common sub setup (flagging the sub dead when it fails), then
// sets the start pattern, rotations, base position, spread direction, path
// parameters and random path rotations from the parent's data.

#include "include/vu0.h"

class classEFFECT;
struct EFC_PCKT_POLYGON;
struct EFC_PCKT_GEN_POLYGON;
struct EFC_PATH_DATA;

struct EFC_SET_PATH_PARAM {
    unsigned char mType;            // +0x0
    unsigned char mFlag;            // +0x1
    unsigned short mTimer;          // +0x2
    unsigned int mScale;            // +0x4
    unsigned int mRange;            // +0x8
    EFC_PATH_DATA *pPath;           // +0xc
};

struct EFC_PATH_ROT {
    unsigned int bas0 : 9;
    unsigned int rnd0 : 7;
    unsigned int _b16 : 1;
    unsigned int sig0 : 2;
    unsigned int bas1 : 5;
    unsigned int rnd1 : 4;
    unsigned int sig1 : 2;
    unsigned int _b30 : 2;
};

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[3];
    unsigned char seq0;            // +0x03
    unsigned char _pad_4[0x20 - 4];
    unsigned char seq0_;           // +0x20
    unsigned char seq1_;           // +0x21
    unsigned char seq2;            // +0x22
    unsigned char seq3;            // +0x23
    unsigned char _pad_24[4];
    unsigned char rot0_bits;       // +0x28
    unsigned char rot1_bits;       // +0x29
    unsigned char _pad_2a[0x44 - 0x2a];
    unsigned short rot0_spd;       // +0x44
    unsigned short rot1_spd;       // +0x46
    float box_x;                   // +0x48
    float box_y;                   // +0x4c
    float box_z;                   // +0x50
    unsigned short spread_x;       // +0x54
    unsigned short spread_y;       // +0x56
    EFC_PATH_ROT path_rot;         // +0x58
    unsigned char _pad_5c[4];
    EFC_SET_PATH_PARAM path;       // +0x60
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mRot0;          // +0x24
    unsigned short mRot1;          // +0x26
    unsigned char _pad_28[0x48 - 0x28];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    unsigned char _pad_94[0xac - 0x94];
    EFC_PATH_DATA * mpPath;        // +0xac
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mRot0;          // +0x24
    unsigned short mRot1;          // +0x26
    unsigned char _pad_28[0x48 - 0x28];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    short mDir_z;                  // +0x4c
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    EFC_SET_PATH_PARAM mPath;      // +0x60
    unsigned char _pad_70[0x10];
    sceVu0FVECTOR mBase;           // +0x80
    unsigned char _pad_90[0x9e - 0x90];
    short mRot1_spd;               // +0x9e
    unsigned char _pad_a0[0xa9 - 0xa0];
    signed char mPath_rot1;        // +0xa9
    unsigned char _pad_aa[2];
    short mRot0_spd;               // +0xac
    short mPath_rot0;              // +0xae
    void efc_set_path_gen_sub_init_event(classEFC_SET_GENERATOR_MAIN * pMain, unsigned int Mat_flag);
};

extern float DAT_004272f0[64];

extern "C" int efc_set_generator_sub_init_common(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);
extern "C" void calc_efc_set_path_ofs(EFC_SET_PATH_PARAM *, short *, float *);

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_OFS   ((float *)0x70000000)
#define SPR_MAT   ((float (*)[4])0x70000240)
#define SPR_ANGLE ((short *)0x70000280)

inline short ofs_calc(unsigned short ofs, unsigned short r)
{
    int v;

    if (!(ofs & 0xf000)) {
        if (ofs & 0x800) {
            v = -(short)(ofs & 0x7ff);
        } else {
            v = (short)(ofs & 0x7ff);
        }
        return v;
    } else {
        short t = (ofs & 0x7ff) + (r & (0xfff >> (12 - (ofs >> 12))));
        if (ofs & 0x800) {
            v = -t;
        } else {
            v = t;
        }
        return v;
    }
}

inline unsigned short spread_calc(unsigned short a, unsigned short r)
{
    if (!(a & 0xf000)) {
        return a & 0xfff;
    } else {
        return (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
}

void classEFC_SET_GENERATOR_SUB::efc_set_path_gen_sub_init_event(classEFC_SET_GENERATOR_MAIN * pMain, unsigned int Mat_flag)
{
    EFC_SET_DATA_GENERATOR * pData = pMain->mpData;
    EFC_SET_PATH_PARAM * pParam = &mPath;
    float * pFrnd = DAT_004272f0;
    unsigned int smin;
    unsigned int smax;
    unsigned int bas;
    unsigned int rnd;
    unsigned int sig;
    unsigned int w;

    mStatus = pMain->mStatus | 1;
    if (!efc_set_generator_sub_init_common(this, pMain,
        RAND_STEP(), RAND_STEP() >> 3, RAND_STEP() >> 6, RAND_STEP() >> 9)) {
        mStatus |= 0x8000;
        return;
    }
    seq_pat_no_calc((classEFFECT *)this, pData->seq0_, pData->seq1_, pData->seq2, pData->seq3,
                    RAND_STEP(), RAND_STEP() >> 3, 0);
    mRot0 = pMain->mRot0 + ((RAND_STEP() >> 6) & (0xfff >> (12 - pData->rot0_bits)));
    mRot1 = (pMain->mRot1 + ((RAND_STEP() >> 9) & (0xfff >> (12 - pData->rot1_bits)))) & 0xfff;
    mRot0_spd = ofs_calc(pData->rot0_spd, RAND_STEP());
    mRot1_spd = ofs_calc(pData->rot1_spd, RAND_STEP() >> 3);
    sceVu0CopyVector(mBase, pMain->mPos);
    mBase[0] += pData->box_x * (2.0f * pFrnd[(RAND_STEP() >> 3) & 0x3f] - 1.0f);
    mBase[1] += pData->box_y * (2.0f * pFrnd[(RAND_STEP() >> 6) & 0x3f] - 1.0f);
    mBase[2] += pData->box_z * (2.0f * pFrnd[(RAND_STEP() >> 9) & 0x3f] - 1.0f);
    mDir_x = spread_calc(pData->spread_x, RAND_STEP() >> 3);
    mDir_y = spread_calc(pData->spread_y, RAND_STEP() >> 6);
    mDir_z = 0;

    *pParam = pData->path;
    pParam->pPath = pMain->mpPath;
    smin = pParam->mRange & 0xffff;
    smax = (pParam->mRange >> 16) & 0xffff;
    {
        unsigned short t;
        if (smin == smax) {
            t = smin;
        } else {
            t = smin + RAND_STEP() % (smax - smin + 1);
        }
        pParam->mTimer = t;
    }

    w = *(unsigned int *)&pData->path_rot;
    bas = w & 0x1ff;
    rnd = (w >> 9) & 0x7f;
    sig = (w >> 17) & 3;
    {
        short v;
        if (rnd == 0) {
            v = bas;
        } else {
            v = bas + (RAND_STEP() >> 3) % rnd;
        }
        mPath_rot0 = v;
    }
    if (sig == 1) {
        mPath_rot0 = -mPath_rot0;
    } else if (sig == 2) {
        if ((RAND_STEP() >> 6) & 1) {
            mPath_rot0 = -mPath_rot0;
        }
    }

    w = *(unsigned int *)&pData->path_rot;
    bas = (w >> 19) & 0x1f;
    rnd = (w >> 24) & 0xf;
    sig = (w >> 28) & 3;
    {
        signed char v;
        if (rnd == 0) {
            v = bas;
        } else {
            v = bas + (RAND_STEP() >> 3) % rnd;
        }
        mPath_rot1 = v;
    }
    if (sig == 1) {
        mPath_rot1 = -mPath_rot1;
    } else if (sig == 2) {
        if ((RAND_STEP() >> 6) & 1) {
            mPath_rot1 = -mPath_rot1;
        }
    }

    SPR_ANGLE[0] = pMain->mDir_x + mDir_x;
    SPR_ANGLE[1] = pMain->mDir_y + mDir_y;
    SPR_ANGLE[2] = 0;
    calc_efc_set_path_ofs(pParam, SPR_ANGLE, SPR_OFS);
    if (Mat_flag) {
        sceVu0ApplyMatrix(SPR_OFS, SPR_MAT, SPR_OFS);
    }
    Vu0AddVector(mPos, SPR_OFS, mBase);
}

#endif

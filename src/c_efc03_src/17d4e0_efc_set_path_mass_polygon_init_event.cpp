// Recovered from c_efc03_src.cpp: efc_set_path_mass_polygon_init_event at 0x17d4e0, 2352 bytes.
// efc path mass polygon init (event)

#ifndef RECOVERED_EFC_SET_PATH_MASS_POLYGON_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_PATH_MASS_POLYGON_INIT_EVENT_CPP

// classEFC_SET_GENERATOR_MAIN::efc_set_path_mass_polygon_init_event at 0x17d4e0,
// 2352 bytes. Initialises one path-following mass-polygon packet: the
// common polygon setup, start pattern, two rotations and their speeds, a
// random base position in the generator box, the spread direction, the
// path parameters (random start timer in [min, max]), the two random path
// rotations with their sign rules, and the first offset along the path.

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
    unsigned char _pad_4[0x22 - 4];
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

struct EFC_PCKT_PATH_MASS_POLYGON {
    unsigned char _pad_0[0x1c];
    short rot0;                    // +0x1c
    short rot1;                    // +0x1e
    sceVu0FVECTOR pos;             // +0x20
    unsigned char _pad_30[0x10];
    sceVu0FVECTOR base;            // +0x40
    unsigned char _pad_50;
    unsigned char flag;            // +0x51
    unsigned char _pad_52[0x5c - 0x52];
    short rot0_spd;                // +0x5c
    short rot1_spd;                // +0x5e
    signed char path_rot1;         // +0x60
    unsigned char _pad_61;
    short path_rot0;               // +0x62
    short dir_x;                   // +0x64
    short dir_y;                   // +0x66
    short dir_z;                   // +0x68
    unsigned char _pad_6a[6];
    EFC_SET_PATH_PARAM path;       // +0x70
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x24];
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
    void efc_set_path_mass_polygon_init_event(EFC_PCKT_PATH_MASS_POLYGON * pPckt, unsigned int Mat_flag);
};

extern float DAT_004272f0[64];

extern "C" void efc_set_generator_pckt_polygon_init_common(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int, unsigned int, unsigned int, unsigned int);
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

void classEFC_SET_GENERATOR_MAIN::efc_set_path_mass_polygon_init_event(EFC_PCKT_PATH_MASS_POLYGON * pPckt, unsigned int Mat_flag)
{
    EFC_SET_DATA_GENERATOR * pData = mpData;
    EFC_SET_PATH_PARAM * pParam = &pPckt->path;
    float * pFrnd = DAT_004272f0;
    unsigned int smin;
    unsigned int smax;
    unsigned int bas;
    unsigned int rnd;
    unsigned int sig;
    unsigned int w;

    pPckt->flag = 0;
    efc_set_generator_pckt_polygon_init_common(this, (EFC_PCKT_GEN_POLYGON *)pPckt,
        RAND_STEP(), RAND_STEP() >> 3, RAND_STEP() >> 6, RAND_STEP() >> 9);
    seq_pat_no_calc((classEFFECT *)this, pData->seq0, pData->seq0, pData->seq2, pData->seq3,
                    RAND_STEP(), RAND_STEP() >> 3, (EFC_PCKT_POLYGON *)pPckt);
    pPckt->rot0 = mRot0 + ((RAND_STEP() >> 6) & (0xfff >> (12 - pData->rot0_bits)));
    pPckt->rot1 = (mRot1 + ((RAND_STEP() >> 9) & (0xfff >> (12 - pData->rot1_bits)))) & 0xfff;
    pPckt->rot0_spd = ofs_calc(pData->rot0_spd, RAND_STEP() >> 3);
    pPckt->rot1_spd = ofs_calc(pData->rot1_spd, RAND_STEP() >> 6);
    sceVu0CopyVector(pPckt->base, mPos);
    pPckt->base[0] += pData->box_x * (2.0f * pFrnd[(RAND_STEP() >> 3) & 0x3f] - 1.0f);
    pPckt->base[1] += pData->box_y * (2.0f * pFrnd[(RAND_STEP() >> 6) & 0x3f] - 1.0f);
    pPckt->base[2] += pData->box_z * (2.0f * pFrnd[(RAND_STEP() >> 9) & 0x3f] - 1.0f);
    pPckt->dir_x = spread_calc(pData->spread_x, RAND_STEP() >> 3);
    pPckt->dir_y = spread_calc(pData->spread_y, RAND_STEP() >> 6);
    pPckt->dir_z = 0;

    *pParam = pData->path;
    pParam->pPath = mpPath;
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
        pPckt->path_rot0 = v;
    }
    if (sig == 1) {
        pPckt->path_rot0 = -pPckt->path_rot0;
    } else if (sig == 2) {
        if ((RAND_STEP() >> 6) & 1) {
            pPckt->path_rot0 = -pPckt->path_rot0;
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
        pPckt->path_rot1 = v;
    }
    if (sig == 1) {
        pPckt->path_rot1 = -pPckt->path_rot1;
    } else if (sig == 2) {
        if ((RAND_STEP() >> 6) & 1) {
            pPckt->path_rot1 = -pPckt->path_rot1;
        }
    }

    SPR_ANGLE[0] = mDir_x + pPckt->dir_x;
    SPR_ANGLE[1] = mDir_y + pPckt->dir_y;
    SPR_ANGLE[2] = 0;
    calc_efc_set_path_ofs(pParam, SPR_ANGLE, SPR_OFS);
    if (Mat_flag) {
        sceVu0ApplyMatrix(SPR_OFS, SPR_MAT, SPR_OFS);
    }
    Vu0AddVector(pPckt->pos, SPR_OFS, pPckt->base);
}

#endif

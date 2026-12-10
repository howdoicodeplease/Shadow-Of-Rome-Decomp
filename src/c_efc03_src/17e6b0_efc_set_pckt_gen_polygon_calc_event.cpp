// Recovered from c_efc03_src.cpp: efc_set_pckt_gen_polygon_calc_event at 0x17e6b0, 1296 bytes.
// pckt gen polygon calc; named seed

#ifndef RECOVERED_EFC_SET_PCKT_GEN_POLYGON_CALC_EVENT_CPP
#define RECOVERED_EFC_SET_PCKT_GEN_POLYGON_CALC_EVENT_CPP

// Recovered from efc_set_generator.cpp: classEFC_SET_GENERATOR_MAIN::
// efc_set_pckt_gen_polygon_calc_event at 0x17e6b0, 1296 bytes. The packet version
// of efc_set_generator_sub_calc: places one generated polygon packet with a
// random offset, spread direction, speed and gravity, optionally adds the
// global wind (0x4e74d0, 0x4e74e0), and clears its move flags when it has
// no motion. Uses the same scratchpad work area.

#include "include/vu0.h"

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[0x35];
    unsigned char wind_flag;       // +0x35
    unsigned char _pad_36[0x48 - 0x36];
    float box_x;                   // +0x48
    float box_y;                   // +0x4c
    float box_z;                   // +0x50
    unsigned short spread_x;       // +0x54
    unsigned short spread_y;       // +0x56
    float spd;                     // +0x58
    float spd_rand;                // +0x5c
    float add;                     // +0x60
    float add_rand;                // +0x64
    float gravity;                 // +0x68
    float gravity_rand;            // +0x6c
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x48];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    void efc_set_pckt_gen_polygon_calc_event(struct EFC_PCKT_GEN_POLYGON * pPckt, unsigned int Mat_flag);
};

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR pos;             // +0x20
    sceVu0FVECTOR spd;             // +0x30
    sceVu0FVECTOR add;             // +0x40
    unsigned char _pad_50;
    unsigned char flag;            // +0x51
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];
// Global wind added to the speed and acceleration.
extern sceVu0FVECTOR DAT_004e74d0;
extern sceVu0FVECTOR DAT_004e74e0;

extern "C" void Vu0_make_matrix_YXZ(void *, short *);

// Pseudo-random seed of the event effects, stepped in place as one assignment expression.
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_OFS   ((float *)0x70000000)
#define SPR_DIR   ((float *)0x70000010)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_MAT   ((float (*)[4])0x70000240)
#define SPR_ANGLE ((short *)0x70000280)

void classEFC_SET_GENERATOR_MAIN::efc_set_pckt_gen_polygon_calc_event(EFC_PCKT_GEN_POLYGON * pPckt, unsigned int Mat_flag)
{
    EFC_SET_DATA_GENERATOR * pData = mpData;
    float * pFrnd = DAT_004272f0;
    unsigned short r;
    unsigned short a;

    SPR_OFS[0] = pData->box_x * (2.0f * pFrnd[(RAND_STEP() >> 3) & 0x3f] - 1.0f);
    SPR_OFS[1] = pData->box_y * (2.0f * pFrnd[(RAND_STEP() >> 6) & 0x3f] - 1.0f);
    SPR_OFS[2] = pData->box_z * (2.0f * pFrnd[(RAND_STEP() >> 9) & 0x3f] - 1.0f);
    ((int *)SPR_OFS)[3] = 0;

    r = RAND_STEP() >> 3;
    a = pData->spread_x;
    if (!(a & 0xf000)) {
        a = a & 0xfff;
    } else {
        a = (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
    SPR_ANGLE[0] = mDir_x + a;
    r = RAND_STEP() >> 6;
    a = pData->spread_y;
    if (!(a & 0xf000)) {
        a = a & 0xfff;
    } else {
        a = (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
    SPR_ANGLE[1] = mDir_y + a;
    SPR_ANGLE[2] = 0;
    Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);

    Vu0SetVectorXYZ1(SPR_DIR, 0.0f, 0.0f, 1.0f);
    SPR_DIR[3] = 0.0f;
    sceVu0ApplyMatrix(SPR_DIR, SPR_ROT, SPR_DIR);
    if (Mat_flag) {
        sceVu0ApplyMatrix(SPR_OFS, SPR_MAT, SPR_OFS);
        sceVu0ApplyMatrix(SPR_DIR, SPR_MAT, SPR_DIR);
    }
    Vu0AddVector(pPckt->pos, SPR_OFS, mPos);
    sceVu0ScaleVector(pPckt->spd, SPR_DIR, pData->spd + pData->spd_rand * pFrnd[(RAND_STEP() >> 3) & 0x3f]);
    sceVu0ScaleVector(pPckt->add, SPR_DIR, pData->add + pData->add_rand * pFrnd[(RAND_STEP() >> 6) & 0x3f]);
    pPckt->add[1] -= pData->gravity + pData->gravity_rand * pFrnd[(RAND_STEP() >> 9) & 0x3f];
    if (pData->wind_flag) {
        Vu0AddVector(pPckt->spd, pPckt->spd, DAT_004e74d0);
        Vu0AddVector(pPckt->add, pPckt->add, DAT_004e74e0);
    }
    if (0.0f == pPckt->spd[0] && 0.0f == pPckt->spd[1] && 0.0f == pPckt->spd[2] &&
        0.0f == pPckt->add[0] && 0.0f == pPckt->add[1] && 0.0f == pPckt->add[2]) {
        pPckt->flag &= 0xf3;
    }
}

#endif

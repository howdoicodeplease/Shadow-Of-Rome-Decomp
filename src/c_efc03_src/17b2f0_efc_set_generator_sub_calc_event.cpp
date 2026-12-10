// Recovered from c_efc03_src.cpp: efc_set_generator_sub_calc_event at 0x17b2f0, 1232 bytes.
// generator sub calc; named seed

#ifndef RECOVERED_EFC_SET_GENERATOR_SUB_CALC_EVENT_CPP
#define RECOVERED_EFC_SET_GENERATOR_SUB_CALC_EVENT_CPP

// Recovered from efc_set_generator.cpp: classEFC_SET_GENERATOR_SUB::
// efc_set_generator_sub_calc_event at 0x17b2f0, 1232 bytes. Places one particle
// of a generator: a random offset inside the generator box, a direction
// spread randomly around the generator's own (rotated by the parent matrix
// when Mat_flag is set), and a random speed and gravity. A particle that
// ends up with no motion at all loses its move flags. The scratchpad holds
// the work vectors: the offset at 0x70000000, the direction at 0x70000010,
// the rotation matrix at 0x70000200, the parent matrix at 0x70000240 and
// the rotation angles at 0x70000280.

#include "include/vu0.h"

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[0x48];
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
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x50 - 0x12];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    sceVu0FVECTOR mSpd;            // +0x70
    sceVu0FVECTOR mAdd;            // +0x80
    void efc_set_generator_sub_calc_event(classEFC_SET_GENERATOR_MAIN * pMain, unsigned int Mat_flag);
};

// Table of 64 random fractions in [0, 1).
extern float DAT_004272f0[64];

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

void classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_calc_event(classEFC_SET_GENERATOR_MAIN * pMain, unsigned int Mat_flag)
{
    EFC_SET_DATA_GENERATOR * pData = pMain->mpData;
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
    SPR_ANGLE[0] = pMain->mDir_x + a;
    r = RAND_STEP() >> 6;
    a = pData->spread_y;
    if (!(a & 0xf000)) {
        a = a & 0xfff;
    } else {
        a = (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
    SPR_ANGLE[1] = pMain->mDir_y + a;
    SPR_ANGLE[2] = 0;
    Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);

    Vu0SetVectorXYZ1(SPR_DIR, 0.0f, 0.0f, 1.0f);
    SPR_DIR[3] = 0.0f;
    sceVu0ApplyMatrix(SPR_DIR, SPR_ROT, SPR_DIR);
    if (Mat_flag) {
        sceVu0ApplyMatrix(SPR_OFS, SPR_MAT, SPR_OFS);
        sceVu0ApplyMatrix(SPR_DIR, SPR_MAT, SPR_DIR);
    }
    Vu0AddVector(mPos, SPR_OFS, pMain->mPos);
    sceVu0CopyVector(mPos_old, mPos);
    sceVu0ScaleVector(mSpd, SPR_DIR, pData->spd + pData->spd_rand * pFrnd[(RAND_STEP() >> 3) & 0x3f]);
    sceVu0ScaleVector(mAdd, SPR_DIR, pData->add + pData->add_rand * pFrnd[(RAND_STEP() >> 6) & 0x3f]);
    mAdd[1] -= pData->gravity + pData->gravity_rand * pFrnd[(RAND_STEP() >> 9) & 0x3f];
    if (0.0f == mSpd[0] && 0.0f == mSpd[1] && 0.0f == mSpd[2] &&
        0.0f == mAdd[0] && 0.0f == mAdd[1] && 0.0f == mAdd[2]) {
        mStatus &= 0xffe7;
    }
}

#endif

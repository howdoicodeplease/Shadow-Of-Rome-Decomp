// Recovered from c_efc09.cpp: Set_foot_efc3 at 0x1ce330, 280 bytes.
// small thread: Set_foot_efc3 (Vu0IntToFloat from vu0.h)

#ifndef RECOVERED_SET_FOOT_EFC3_CPP
#define RECOVERED_SET_FOOT_EFC3_CPP

// Set_foot_efc3  0x1ce330  (280 bytes)  from c_efc09.cpp
// Spawns footstep effect id with the variant picked by the ground's sound
// attribute at pos, and darkens its colour by how much the spot is in
// shadow. Returns how many effects
// were created.

#include "include/vu0.h"

class classLIGHT {
public:
    float get_cover_rate(float *pos);
};

class classSND_ATR {
public:
    int get_sndatr_id(unsigned char (*sndatr)[4], float *pos, float range);
};

class classEFFECT {
public:
    unsigned char _pad_0[0x20];
    unsigned char mRgb[3]; // +0x20
    unsigned char _pad_23[0x50 - 0x23];
    float mPos[4]; // +0x50
};

extern classLIGHT DAT_00503b80;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));

classEFFECT *Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);

unsigned int Set_foot_efc3(float *pos, unsigned int id)
{
    unsigned char sndatr[4][4];
    classEFFECT *pEfc;
    float rate;
    unsigned int i;

    i = 0;
    DAT_004b1f54.get_sndatr_id(sndatr, pos, 5.0f);
    if (sndatr[0][0] == 255)
        return 0;
    if ((pEfc = Set_tbl_efc_pos(id, sndatr[0][0], 0x8000, pos)) != 0) {
        rate = DAT_00503b80.get_cover_rate(pEfc->mPos);
        pEfc->mRgb[0] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[0]));
        pEfc->mRgb[1] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[1]));
        pEfc->mRgb[2] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[2]));
        i++;
    }
    return i;
}

#endif

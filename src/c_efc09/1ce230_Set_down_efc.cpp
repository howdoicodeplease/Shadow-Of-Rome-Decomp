// Recovered from c_efc09.cpp: Set_down_efc at 0x1ce230, 244 bytes.
// small thread: Set_down_efc (Vu0IntToFloat from vu0.h)

#ifndef RECOVERED_SET_DOWN_EFC_CPP
#define RECOVERED_SET_DOWN_EFC_CPP

// Set_down_efc  0x1ce230  (244 bytes)  from c_efc09.cpp
// Spawns the knock-down dust effect at pos and darkens its colour by how
// much the spot is in shadow. Returns how many effects were created.

#include "include/vu0.h"

class classLIGHT;

class classEFFECT {
public:
    unsigned char _pad_0[0x20];
    unsigned char mRgb[3]; // +0x20
    unsigned char _pad_23[0x50 - 0x23];
    float mPos[4]; // +0x50
};

extern classLIGHT DAT_00503b80;

classEFFECT *Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);

class classLIGHT {
public:
    float get_cover_rate(float *pos);
};

unsigned int Set_down_efc(float *pos, unsigned int id, unsigned int type)
{
    classEFFECT *pEfc;
    float rate;
    unsigned int i;

    i = 0;
    if (id == 255)
        return 0;
    if ((pEfc = Set_tbl_efc_pos(type + 3, id, 0x8000, pos)) != 0) {
        rate = DAT_00503b80.get_cover_rate(pEfc->mPos);
        pEfc->mRgb[0] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[0]));
        pEfc->mRgb[1] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[1]));
        pEfc->mRgb[2] = (int)(rate * Vu0IntToFloat(pEfc->mRgb[2]));
        i++;
    }
    return i;
}

#endif

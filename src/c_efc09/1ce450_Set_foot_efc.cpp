// Recovered from c_efc09.cpp: Set_foot_efc at 0x1ce450, 356 bytes.
// group1 clean C

#ifndef RECOVERED_SET_FOOT_EFC_CPP
#define RECOVERED_SET_FOOT_EFC_CPP

// Recovered from c_efc09.cpp: Set_foot_efc at 0x1ce450, 356 bytes.
// Footstep dust: none for id 0xff, 5 or 6 or when the foot is in water;
// otherwise one table effect, its colour dimmed by how much the spot is in
// shadow and made half again as large in rain (flag 0x800). Returns the
// count set.

#include "include/vu0.h"

struct EFC_WORK {
    unsigned char _pad_0[0x20];
    unsigned char mRgba[4];         // +0x20
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[0x50 - 0x26];
    float mPos[4];                  // +0x50
};

class classLIGHT {
public:
    float get_cover_rate(float *);
};

extern classLIGHT DAT_00503b80;
extern unsigned int DAT_004e483c;

EFC_WORK *Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
int Effect_ck_water(float *);

unsigned int Set_foot_efc(float *pos, unsigned int id, unsigned int type)
{
    EFC_WORK *pEfc;
    unsigned int num = 0;
    float rate;

    if (id == 0xff || id == 6 || id == 5) {
        return 0;
    }
    if (Effect_ck_water(pos)) {
        return 0;
    }
    if ((pEfc = Set_tbl_efc_pos(type, id, 0x8000, pos)) != 0) {
        rate = DAT_00503b80.get_cover_rate(pEfc->mPos);
        pEfc->mRgba[0] = (int)(rate * Vu0IntToFloat(pEfc->mRgba[0]));
        pEfc->mRgba[1] = (int)(rate * Vu0IntToFloat(pEfc->mRgba[1]));
        pEfc->mRgba[2] = (int)(rate * Vu0IntToFloat(pEfc->mRgba[2]));
        if (DAT_004e483c & 0x800) {
            pEfc->mSize += pEfc->mSize >> 1;
        }
        num++;
    }
    return num;
}

#endif

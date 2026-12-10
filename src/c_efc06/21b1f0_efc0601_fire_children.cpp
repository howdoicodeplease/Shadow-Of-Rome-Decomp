// Recovered from c_efc06.cpp: efc0601_fire_children at 0x21b1f0, 192 bytes.
// old position copy uses sceVu0CopyVector

#ifndef RECOVERED_EFC0601_FIRE_CHILDREN_CPP
#define RECOVERED_EFC0601_FIRE_CHILDREN_CPP

#include "include/vu0.h"

struct EFC_PARENT {
    unsigned char m0;
    unsigned char _pad_1[0x1b - 1];
    unsigned char m1B;
};

class classEFC06 {
public:
    unsigned char _pad_0[0x10];
    unsigned short flag;
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char m23;
    unsigned short m24;
    unsigned short m26;
    unsigned char _pad_28[0x40 - 0x28];
    EFC_PARENT* pParent;
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR old_pos;
    void efc0601_fire_children();
};

void classEFC06::efc0601_fire_children()
{
    EFC_PARENT* pParent = this->pParent;
    if (pParent) {
        if (pParent->m1B == 1 || (pParent->m0 & 0x18)) {
            flag |= 0x8000;
            m23 = 0;
            return;
        }
        if (pParent->m1B == 2) {
            flag &= ~1;
        }
        else {
            flag |= 1;
        }
    }
    sceVu0CopyVector(old_pos, pos);
    pos[1] += 2.4375f;
    m24 += 4;
    m26 += 51;
}

#endif

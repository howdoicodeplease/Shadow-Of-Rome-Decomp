// Recovered from c_weapon_man.cpp: Weapon_set at 0x308630, 136 bytes.
// pos copy uses sceVu0CopyVector

#ifndef RECOVERED_WEAPON_SET_CPP
#define RECOVERED_WEAPON_SET_CPP

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char _pad_0[0x18];
    unsigned char status;
    unsigned char _pad_19[0x3c0 - 0x19];
    sceVu0FVECTOR pos;
    short rot[3];
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;

classWEAPON* Weapon_set(int id, int type, int kind, float* pos, int dir_y, int status)
{
    classWEAPON* pWep = (classWEAPON*)Work_man.malloc(4, id, type, kind);
    if (pWep) {
        sceVu0CopyVector(pWep->pos, pos);
        pWep->rot[0] = 0;
        pWep->rot[1] = dir_y;
        pWep->rot[2] = 0;
        pWep->status = status;
    }
    return pWep;
}

#endif

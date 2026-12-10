// Recovered from c_enemy_man.cpp: view_camera_move at 0x1d18a0, 168 bytes.
// flags at +0x30 are a 64-bit field (ld)

#ifndef RECOVERED_VIEW_CAMERA_MOVE_CPP
#define RECOVERED_VIEW_CAMERA_MOVE_CPP

#include "include/vu0.h"

struct MOTION_INFO {
    unsigned char _pad_0[10];
    unsigned char joint;
};

extern MOTION_INFO** DAT_00432c40[];
extern unsigned int DAT_005233a4;
extern sceVu0FVECTOR DAT_005232b0;

class classEMNPC_CORE {
public:
    unsigned char m0;
    unsigned char _pad_1[7];
    unsigned char m8;
    unsigned char m9;
    unsigned char _pad_a[0x30 - 0xa];
    unsigned long long m30;
    unsigned char _pad_38[0xe0 - 0x38];
    unsigned char* mE0;
    unsigned char _pad_e4[0x382 - 0xe4];
    short m382;
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x394];
    classEMNPC_CORE* m394;
    void view_camera_move();
};

void classENEMY_MAN::view_camera_move()
{
    classEMNPC_CORE* pEm = m394;
    if (pEm == 0) {
        return;
    }
    if ((pEm->m0 & 8) || (pEm->m30 & 0x4fe) || pEm->m382 < 0) {
        m394 = 0;
        return;
    }
    DAT_005233a4 |= 0x8000;
    sceVu0CopyVector(DAT_005232b0,
                     (float*)(pEm->mE0 + DAT_00432c40[pEm->m8][pEm->m9]->joint * 64 + 48));
}

#endif

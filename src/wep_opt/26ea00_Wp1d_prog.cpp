// Recovered from wep_opt.cpp: Wp1d_prog at 0x26ea00, 144 bytes.
// position copy uses sceVu0CopyVector

#ifndef RECOVERED_WP1D_PROG_CPP
#define RECOVERED_WP1D_PROG_CPP

#include "include/vu0.h"

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x270 - 0xa0];
    short m270;
    short m272;
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char m397;
    signed char m398;
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;
void Set_all_tbl_efc_pos(unsigned short id, unsigned int flag, float* pos);

void Wp1d_prog(classWEAPON* pWep)
{
    classCTRL* pCtrl;
    if (pWep->m397 == 9 && pWep->m398 != 9) {
        pCtrl = (classCTRL*)Work_man.malloc(12, 28, 2, 0);
        if (pCtrl) {
            sceVu0CopyVector(pCtrl->pos, pWep->pos);
            pCtrl->m270 = 60;
            pCtrl->m272 = 2400;
        }
        Set_all_tbl_efc_pos(77, 1024, pWep->pos);
    }
}

#endif

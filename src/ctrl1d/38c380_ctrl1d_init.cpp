// Recovered from ctrl1d.cpp: ctrl1d_init at 0x38c380, 140 bytes.
// the move table at 0x47e030 has no DWARF name; called through ctrl1d_move_tbl

#ifndef RECOVERED_CTRL1D_INIT_CPP
#define RECOVERED_CTRL1D_INIT_CPP

#include "include/vu0.h"

class classCTRL;
typedef void (*CTRL_FUNC)(classCTRL*);
extern CTRL_FUNC ctrl1d_move_tbl[];

struct CTRL1D_FREE {
    sceVu0FVECTOR pos;
};

class classCTRL {
public:
    unsigned char _pad_0[0x14];
    unsigned char m14;
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x3a4 - 0xa0];
    CTRL1D_FREE* pFree;
    unsigned char _pad_3a8[0x3b0 - 0x3a8];
    int m3b0;
};

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float* Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);

void ctrl1d_init(classCTRL* pCtrl)
{
    CTRL1D_FREE* pCf = pCtrl->pFree;
    sceVu0CopyVector(pCf->pos, pCtrl->pos);
    pCtrl->m14 = 1;
    pCtrl->m15 = 0;
    pCtrl->m16 = 0;
    pCtrl->m17 = 0;
    ctrl1d_move_tbl[pCtrl->m15](pCtrl);
    pCtrl->m3b0 = 0;
    se_call(0x110c00, (unsigned int)pCtrl, pCtrl->pos, 0, 0, 0);
}

#endif

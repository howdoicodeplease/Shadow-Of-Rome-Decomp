// Recovered from pl_common.cpp: Pl_drag_ck at 0x15fd30, 188 bytes.
// two sceVu0CopyVector copies, y raised by 20, Adj_scr_line_check

#ifndef RECOVERED_PL_DRAG_CK_CPP
#define RECOVERED_PL_DRAG_CK_CPP

// Recovered from pl_common.cpp: Pl_drag_ck at 0x15fd30, 188 bytes.
// Checks whether the player can drag the held character: both positions
// raised by 20 must have a clear screen line between them.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos; // +0x90
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;                       // +0x090
    unsigned char _pad_a0[0x448 - 0xa0];
    unsigned long status;           // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classCHARACTER* pChar;          // +0x484
    unsigned char _pad_488[0x7f4 - 0x488];
    unsigned int flag;              // +0x7f4
};

extern classADJ_SCR_MAN* pAdj_scr_man;
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

unsigned int Pl_drag_ck(classPLAYER * pPl)
{
    classCHARACTER * pChar = pPl->pChar;
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;

    sceVu0CopyVector(pos0, pChar->pos);
    sceVu0CopyVector(pos1, pPl->pos);
    pos0[1] += 20.0f;
    pos1[1] += 20.0f;
    if ((pPl->flag & 0x200000) && (pPl->status & 0xc0) && pChar) {
        if (!Adj_scr_line_check(pAdj_scr_man, 1, pos0, pos1, 0, 0)) {
            return 1;
        }
    }
    return 0;
}

#endif

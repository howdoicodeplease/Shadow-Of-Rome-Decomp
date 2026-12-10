// Recovered from c_adj_scr.cpp: Adj_scr_floor_height_check at 0x1539e0, 68 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_ADJ_SCR_FLOOR_HEIGHT_CHECK_CPP
#define RECOVERED_ADJ_SCR_FLOOR_HEIGHT_CHECK_CPP

#include "include/vu0.h"
class classADJ_SCR_MAN { public: int pad; float floor; };
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN*, float*, float*, float (*)[4], float (*)[4]);
int Adj_scr_floor_height_check(classADJ_SCR_MAN* pManager, float* pos0, float (*pIs_pos)[4], float (*pNormal)[4])
{
    sceVu0FVECTOR pos1;
    sceVu0CopyVector(pos1, pos0);
    pos1[1] = pManager->floor - 1.0f;
    return Adj_scr_floor_height_check_main(pManager, pos0, pos1, pIs_pos, pNormal);
}

#endif

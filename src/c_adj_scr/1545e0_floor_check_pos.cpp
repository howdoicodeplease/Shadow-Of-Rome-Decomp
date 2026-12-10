// Recovered from c_adj_scr.cpp: floor_check_pos at 0x1545e0, 92 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_FLOOR_CHECK_POS_CPP
#define RECOVERED_FLOOR_CHECK_POS_CPP

#include "include/vu0.h"
class classADJ_SCR_MAN { public: int pad; float floor; };
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN*, float*, float*, float (*)[4], float (*)[4]);
class classADJ_SCR_LINE { public: classADJ_SCR_MAN* pManager; int floor_check_pos(float* pos, float* pHeight, float* floor_norm); };
int classADJ_SCR_LINE::floor_check_pos(float* pos, float* pHeight, float* floor_norm)
{
    sceVu0FVECTOR tpos;
    sceVu0FVECTOR pos1;
    classADJ_SCR_MAN* pMan = pManager;
    sceVu0CopyVector(pos1, pos);
    pos1[1] = pMan->floor - 1.0f;
    int rep = Adj_scr_floor_height_check_main(pMan, pos, pos1, (float (*)[4])tpos, (float (*)[4])floor_norm);
    *pHeight = tpos[1];
    return rep;
}

#endif

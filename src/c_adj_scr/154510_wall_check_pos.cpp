// Recovered from c_adj_scr.cpp: wall_check_pos at 0x154510, 104 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_WALL_CHECK_POS_CPP
#define RECOVERED_WALL_CHECK_POS_CPP

#include "include/vu0.h"
class classADJ_SCR_MAN { public: int pad; float floor; };
int Adj_scr_line_check(classADJ_SCR_MAN*, unsigned int, float*, float*, float (*)[4], float (*)[4]);
class classADJ_SCR_LINE { public: classADJ_SCR_MAN* pManager; int wall_check_pos(float* pos, float* pHeight); };
int classADJ_SCR_LINE::wall_check_pos(float* pos, float* pHeight)
{
    sceVu0FVECTOR dummy_vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR pos1;
    sceVu0CopyVector(pos1, pos);
    pos1[1] = pManager->floor - 1.0f;
    int ret = Adj_scr_line_check(pManager, 1, pos1, pos, &is_pos, &dummy_vec);
    *pHeight = is_pos[1];
    return ret;
}

#endif

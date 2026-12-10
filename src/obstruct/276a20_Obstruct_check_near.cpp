// Recovered from obstruct.cpp: Obstruct_check_near at 0x276a20, 536 bytes.
// Obstruct_check_near

#ifndef RECOVERED_OBSTRUCT_CHECK_NEAR_CPP
#define RECOVERED_OBSTRUCT_CHECK_NEAR_CPP

// Recovered from obstruct.cpp: Obstruct_check_near at 0x276a20, 536 bytes.
// Checks the line between two points for anything in the way: the scenery
// (walls, floors, ceilings, as the options ask) and the objects. It
// returns flags for what was hit and writes the hit point; when both
// scenery and an object are hit it reports the one nearer the second
// point.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classWORK_CORE;

extern int DAT_004c8ad0;

extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int Obj_cross_check_near(classWORK_CORE *, float *, float *, float *);
extern "C" float Vu0_distance(float *, float *);

int Obstruct_check_near(classWORK_CORE * pWork, float * pos0, float * pos1, unsigned int opt_flag, float * is_pos)
{
    int func_rep = 0;
    int local_rep;
    int scr_rep = 0;
    int obj_rep = 0;
    int is_type = 0;
    unsigned int local_opt_flag = 0;
    sceVu0FVECTOR scr_is_pos;
    sceVu0FVECTOR obj_is_pos;

    if (opt_flag & 3) {
        if (opt_flag & 1) {
            local_opt_flag |= 1;
        }
        if (opt_flag & 2) {
            local_opt_flag |= 2;
        }
        if (opt_flag & 0x100) {
            local_opt_flag |= 8;
        }
        local_rep = Adj_scr_line_check((classADJ_SCR_MAN *)&DAT_004c8ad0, local_opt_flag | 0x100, pos0, pos1, scr_is_pos, 0);
        if (local_rep) {
            if (local_rep & 1) {
                scr_rep |= 1;
            }
            if (local_rep & 2) {
                scr_rep |= 2;
            }
            if (local_rep & 4) {
                scr_rep |= 4;
            }
            if (local_rep & 8) {
                scr_rep |= 0x10;
            }
            is_type = 1;
        }
    }
    if (opt_flag & 4) {
        if (Obj_cross_check_near(pWork, pos1, pos0, obj_is_pos)) {
            obj_rep |= 8;
            is_type |= 2;
        }
    }
    switch (is_type) {
    case 1:
        sceVu0CopyVector(is_pos, scr_is_pos);
        func_rep = scr_rep;
        break;
    case 2:
        sceVu0CopyVector(is_pos, obj_is_pos);
        func_rep = obj_rep;
        break;
    case 3:
        if (Vu0_distance(pos1, scr_is_pos) <= Vu0_distance(pos1, obj_is_pos)) {
            sceVu0CopyVector(is_pos, scr_is_pos);
            func_rep = scr_rep;
        } else {
            sceVu0CopyVector(is_pos, obj_is_pos);
            func_rep = obj_rep;
        }
        break;
    }
    return func_rep;
}

#endif

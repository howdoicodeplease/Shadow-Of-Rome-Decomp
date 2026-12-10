// Recovered from obstruct.cpp: Obstruct_check at 0x276c40, 288 bytes.
// Obstruct_check: flag translation around Adj_scr_line_check / Obj_cross_check

#ifndef RECOVERED_OBSTRUCT_CHECK_CPP
#define RECOVERED_OBSTRUCT_CHECK_CPP

class classWORK_CORE;
class classADJ_SCR_MAN;

extern classADJ_SCR_MAN DAT_004c8a60;

int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float (*)[4], float (*)[4]);
int Obj_cross_check(classWORK_CORE *, float *, float *);

int Obstruct_check(classWORK_CORE *pWork, float *pos0, float *pos1, unsigned int opt_flag)
{
    int func_rep = 0;
    int local_rep;
    unsigned int local_opt_flag;

    if (opt_flag & 3) {
        local_opt_flag = 0;
        if (opt_flag & 1)
            local_opt_flag |= 1;
        if (opt_flag & 2)
            local_opt_flag |= 2;
        if (opt_flag & 0x100)
            local_opt_flag |= 8;
        local_rep = Adj_scr_line_check(&DAT_004c8a60, local_opt_flag, pos0, pos1, 0, 0);
        if (local_rep) {
            if (local_rep & 1)
                func_rep |= 1;
            if (local_rep & 2)
                func_rep |= 2;
            if (local_rep & 4)
                func_rep |= 4;
            if (local_rep & 8)
                func_rep |= 0x10;
            return func_rep;
        }
    }
    if ((opt_flag & 4) && Obj_cross_check(pWork, pos1, pos0))
        func_rep |= 8;
    return func_rep;
}

#endif

// Recovered from c_em_ctrlcode.cpp: free_arg_get_int at 0x22d5c0, 196 bytes.
// fable clean C (3.0b50)

#ifndef RECOVERED_FREE_ARG_GET_INT_CPP
#define RECOVERED_FREE_ARG_GET_INT_CPP

#include "include/vu0.h"
struct EMC_CODE {
    char pad0[5];
    signed char mLevel;
    char pad6[0x28 - 6];
    int *mpPc[8];
};

class classEM_CTRLCODE {
public:
    char pad0[0x5c4];
    EMC_CODE *mpCode;
    int read_reg(long *pIbuff, float *pFbuff, int id);
    int free_arg_get_int();
    int arg_get()
    {
        return *mpCode->mpPc[mpCode->mLevel]++;
    }
    int arg_reg(long *pi, float *pf)
    {
        int type = arg_get();
        int id = arg_get();
        if (type == 0) {
            *pi = id;
            return 1;
        }
        return read_reg(pi, pf, id);
    }
};

int classEM_CTRLCODE::free_arg_get_int()
{
    signed long ival;
    float fval;

    switch (arg_reg(&ival, &fval)) {
    case 1:
        return ival;
    case 2:
        return Vu0FloatToInt(fval);
    default:
        return 0;
    }
}

#endif

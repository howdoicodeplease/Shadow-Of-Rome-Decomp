// Recovered from c_model_base.cpp: set_base_color at 0x221630, 136 bytes.
// inline_miner clean C; uses #pragma opt_common_subs off

#ifndef RECOVERED_SET_BASE_COLOR_CPP
#define RECOVERED_SET_BASE_COLOR_CPP

#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
// classMODEL_BASE::set_base_color at 0x221630 (c_model_base.cpp).

#include "include/vu0.h"

struct MODEL_PARTS {
    unsigned char _pad_0[0xf0];
    float mBase_color[4];      // +0xf0
    unsigned char _pad_100[0x180 - 0x100];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[104];
    unsigned short mParts_num; // +0x68
    unsigned char _pad_6a[0x7c - 0x6a];
    MODEL_PARTS * mpParts;     // +0x7c
    void set_base_color(unsigned int r, unsigned int g, unsigned int b);
};


void classMODEL_BASE::set_base_color(unsigned int r, unsigned int g, unsigned int b)
{
    int i;

    for (i = 0; i < mParts_num; i++) {
        mpParts[i].mBase_color[0] = Vu0IntToFloat(r);
        mpParts[i].mBase_color[1] = Vu0IntToFloat(g);
        mpParts[i].mBase_color[2] = Vu0IntToFloat(b);
    }
}

#endif

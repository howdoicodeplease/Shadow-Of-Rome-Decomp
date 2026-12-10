// Recovered from c_model_base.cpp: set_parts_base_color at 0x2216c0, 104 bytes.
// group3 clean C

#ifndef RECOVERED_SET_PARTS_BASE_COLOR_CPP
#define RECOVERED_SET_PARTS_BASE_COLOR_CPP

#include "include/vu0.h"

struct MODEL_PARTS {
    unsigned char _pad_0[0xf0];
    float mBase_color[3];          // +0xf0
    unsigned char _pad_fc[0x180 - 0xfc];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x7c];
    MODEL_PARTS *mpParts;          // +0x7c
    void set_parts_base_color(unsigned int parts_no, unsigned int r, unsigned int g, unsigned int b);
};

void classMODEL_BASE::set_parts_base_color(unsigned int parts_no, unsigned int r, unsigned int g, unsigned int b)
{
    mpParts[parts_no].mBase_color[0] = Vu0IntToFloat(r);
    mpParts[parts_no].mBase_color[1] = Vu0IntToFloat(g);
    mpParts[parts_no].mBase_color[2] = Vu0IntToFloat(b);
}

#endif

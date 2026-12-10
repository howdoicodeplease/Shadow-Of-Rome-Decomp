// Recovered from c_em_controller.cpp: com_task_dst_pos_calc at 0x233d70, 184 bytes.
// the default case returns 2, which the compiler reuses from the case-2 compare

#ifndef RECOVERED_COM_TASK_DST_POS_CALC_CPP
#define RECOVERED_COM_TASK_DST_POS_CALC_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0xb60];
    // +0xb60 holds either a position (whose x overlaps the next two
    // fields) or a character pointer, depending on dst_type.
    classCHARACTER* pChara;
    classCHARACTER** ppTarget;
    unsigned char _pad_b68[0xb73 - 0xb68];
    signed char dst_type;
    int com_task_dst_pos_calc(float* dst_pos);
};

int classEM_CONTROLLER::com_task_dst_pos_calc(float* dst_pos)
{
    switch (dst_type) {
    case 1:
        sceVu0CopyVector(dst_pos, (float*)&pChara);
        break;
    case 2:
        sceVu0CopyVector(dst_pos, pChara->pos);
        break;
    case 3:
        if (ppTarget == 0) {
            return 2;
        }
        if (*ppTarget == 0) {
            return 0;
        }
        sceVu0CopyVector(dst_pos, (*ppTarget)->pos);
        break;
    default:
        return 2;
    }
    return 1;
}

#endif

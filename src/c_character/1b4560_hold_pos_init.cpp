// Recovered from c_character.cpp: hold_pos_init at 0x1b4560, 124 bytes.
// libvu0 calls plus EE quadword copy through include/vu0.h

#ifndef RECOVERED_HOLD_POS_INIT_CPP
#define RECOVERED_HOLD_POS_INIT_CPP

#include "include/vu0.h"
void Vu0_make_matrix_Y(float (*mat)[4], short rot);
class classADJ_SCR { public: void prepare(); };
class classCHARACTER {
public:
    char pad[144]; sceVu0FVECTOR pos; sceVu0FVECTOR old_pos; char pad2[178-176]; short dir;
    char pad3[944-180]; classADJ_SCR adj_scr; char pad4[1184-945]; sceVu0FVECTOR hold_ofs;
    void hold_pos_init(classCHARACTER* pCom, float* ofs);
};
void classCHARACTER::hold_pos_init(classCHARACTER* pCom, float* ofs)
{
    sceVu0FMATRIX mat;
    Vu0_make_matrix_Y(mat, pCom->dir);
    sceVu0ApplyMatrix(hold_ofs, mat, ofs);
    sceVu0AddVector(pos, pCom->pos, hold_ofs);
    sceVu0CopyVector(old_pos, pCom->pos);
    adj_scr.prepare();
}

#endif

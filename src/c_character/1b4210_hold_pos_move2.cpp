// Recovered from c_character.cpp: hold_pos_move2 at 0x1b4210, 236 bytes.
// group3 clean C

#ifndef RECOVERED_HOLD_POS_MOVE2_CPP
#define RECOVERED_HOLD_POS_MOVE2_CPP

#include "include/vu0.h"

class classADJ_SCR;

struct MDL_INFO {
    unsigned char _pad_0[0xe0];
    float *m0e0;                   // +0xe0
};

struct MDL_WORK {
    unsigned char _pad_0[0xe0];
    unsigned char *pNode;          // +0xe0
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x51c - 0xa0];
    MDL_WORK *pMdl;                // +0x51c
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x244 - 0xa0];
    float mHold_y;                 // +0x244
    float mHold_z;                 // +0x248
    unsigned char _pad_24c[0x3b0 - 0x24c];
    unsigned char mAdj[16];        // +0x3b0
    void hold_pos_move2(classOBJ_MODEL *pBase, int div, int cnt);
};

extern "C" void prepare(classADJ_SCR *);
extern "C" void old_offset_add(classADJ_SCR *, float *, int);

void classCHARACTER::hold_pos_move2(classOBJ_MODEL *pBase, int div, int cnt)
{
    sceVu0FVECTOR ofs0;

    sceVu0SubVector(ofs0, (float *)(pBase->pMdl->pNode + 0xf0), mPos);
    mHold_y = -ofs0[1];
    if (mHold_y > 30.0f)
        mHold_y = 30.0f;
    mHold_z = -ofs0[2];
    ofs0[1] = 0.0f;
    sceVu0ScaleVector(ofs0, ofs0, Vu0IntToFloat(cnt) / Vu0IntToFloat(div));
    sceVu0AddVector(mPos, mPos, ofs0);
    prepare((classADJ_SCR *)mAdj);
    sceVu0SubVector(ofs0, pBase->mPos, mPos);
    old_offset_add((classADJ_SCR *)mAdj, ofs0, 0);
}

#endif

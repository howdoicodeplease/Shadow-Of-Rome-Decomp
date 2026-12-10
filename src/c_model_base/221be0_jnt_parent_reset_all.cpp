// Recovered from c_model_base.cpp: jnt_parent_reset_all at 0x221be0, 276 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_model_base.cpp: jnt_parent_reset_all at 0x221be0, 276 bytes.
// Rebinds and resets every joint, then clears the parent model pointer.
// Verified byte-exact (0 words, 276/276 bytes) 2026-12-05. Not registered.
// Build: --defsym sceVu0UnitMatrix=0x103328.

#ifndef RECOVERED_JNT_PARENT_RESET_ALL_CPP
#define RECOVERED_JNT_PARENT_RESET_ALL_CPP

#include "include/vu0.h"

struct _JNT_WK {
    float mat[3][4];               // +0x00
    sceVu0FVECTOR pos;             // +0x30
    sceVu0FMATRIX ofs;             // +0x40
    sceVu0FMATRIX m80;             // +0x80
    short ang[4];                  // +0xc0
    unsigned char _pad_c8[8];
    float (*pParent)[4];           // +0xd0
    unsigned char _pad_d4[1];
    unsigned char mParent_jnt_no;  // +0xd5
    unsigned char _pad_d6[0xe0 - 0xd6];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x10];
    float mDir_mat[4][4];          // +0x10
    unsigned char _pad_50[0x6a - 0x50];
    unsigned short mJnt_num;       // +0x6a
    unsigned char _pad_6c[0x74 - 0x6c];
    float (*mpJnt_offset)[4];      // +0x74
    unsigned char _pad_78[0x80 - 0x78];
    _JNT_WK *mpJnt;                // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    float (*mpWmat)[4][4];         // +0x90
    unsigned char _pad_94[0x120 - 0x94];
    classMODEL_BASE *mParentModel; // +0x120
    unsigned char _pad_124[0x164 - 0x124];
    float (*mpWnmat)[4][4];        // +0x164
    void jnt_parent_reset_all(unsigned char flag);
};

void classMODEL_BASE::jnt_parent_reset_all(unsigned char flag)
{
    _JNT_WK * pJnt;
    _JNT_WK * pJnt_end;
    float (*pOfs)[4];
    unsigned int flag1;
    unsigned int flag2;

    flag1 = flag & 1;
    flag2 = flag & 2;
    pJnt = mpJnt;
    pJnt_end = &pJnt[mJnt_num];
    pOfs = mpJnt_offset;
    do {
        if (pJnt->mParent_jnt_no == 0xff)
            pJnt->pParent = (float (*)[4])mDir_mat;
        else
            pJnt->pParent = mpWmat[pJnt->mParent_jnt_no];

        if (!flag1) {
            pJnt->ang[0] = 0;
            pJnt->ang[1] = 0;
            pJnt->ang[2] = 0;
            sceVu0UnitMatrix(pJnt->mat);
        }
        if (!flag2) {
            pJnt->pos[0] = pOfs[0][0];
            pJnt->pos[1] = pOfs[0][1];
            pJnt->pos[2] = pOfs[0][2];
        }
        pJnt++;
        pOfs++;
    } while (pJnt < pJnt_end);
    mDir_mat[3][0] = mpWnmat[0][3][0];
    mDir_mat[3][1] = mpWnmat[0][3][1];
    mDir_mat[3][2] = mpWnmat[0][3][2];
    mParentModel = 0;
}

#endif

// Recovered from c_character.cpp: com_wep_ex_motion_set_sub at 0x1b6b00, 432 bytes.
// big10 clean C

// Recovered from c_character.cpp: classCHARACTER::com_wep_ex_motion_set_sub
// at 0x1b6b00. Writes the weapon extra-motion ids into the four hand joints
// (right and left, two joints each). Negative ids fall back to the first
// one; flag picks the first pair, otherwise the second.

#ifndef RECOVERED_COM_WEP_EX_MOTION_SET_SUB_CPP
#define RECOVERED_COM_WEP_EX_MOTION_SET_SUB_CPP

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0x31c];
    unsigned char mWep_motion;          // +0x31c
    unsigned char _pad_31d;
    unsigned char mWep_ex_motion;       // +0x31e
    unsigned char _pad_31f[816 - 0x31f];
};

class classMODEL {
public:
    unsigned char _pad_0[0x1d0];
    _JNT_WK *pJnt;                      // +0x1d0
    unsigned char _pad_1d4[0x1f8 - 0x1d4];
    signed char mHand_jnt[4];           // +0x1f8
};

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mType;                // +0x01
    unsigned char _pad_2[0x18 - 2];
    unsigned char mPl_mode;             // +0x18
    unsigned char _pad_19[0x21c - 0x19];
    classMODEL *pModel;                 // +0x21c
    void com_wep_ex_motion_set_sub(int flag, int id0, int id1, int id2, int id3);
};

void classCHARACTER::com_wep_ex_motion_set_sub(int flag, int id0, int id1, int id2, int id3)
{
    if (mType == 3 && mPl_mode != 1) {
        return;
    }
    if (id0 == 255) {
        return;
    }
    if (id1 < 0) {
        id1 = id0;
    }
    if (id2 < 0) {
        id2 = id0;
    }
    if (id3 < 0) {
        id3 = id1;
    }
    if (flag) {
        pModel->pJnt[pModel->mHand_jnt[0]].mWep_ex_motion = id0;
        pModel->pJnt[pModel->mHand_jnt[1]].mWep_ex_motion = id2;
        pModel->pJnt[pModel->mHand_jnt[2]].mWep_ex_motion = id0;
        pModel->pJnt[pModel->mHand_jnt[3]].mWep_ex_motion = id2;
    } else {
        pModel->pJnt[pModel->mHand_jnt[0]].mWep_ex_motion = id1;
        pModel->pJnt[pModel->mHand_jnt[1]].mWep_ex_motion = id3;
        pModel->pJnt[pModel->mHand_jnt[2]].mWep_ex_motion = id1;
        pModel->pJnt[pModel->mHand_jnt[3]].mWep_ex_motion = id3;
    }
}

#endif

// Recovered from c_character.cpp: com_update_matrix at 0x1bac40, 912 bytes.
// neck/waist joint twist around update_matrix; table read three times (DWARF has no pInfo local)

// classCHARACTER::com_update_matrix  0x1bac40  (912 bytes)
// Updates the model matrices with the character's neck and waist twist.
// The extra joint rotations (waist X, neck Y, neck X and, for a 0x40
// pose, neck Z at half angle) are applied to the local joint matrices,
// the model is updated, and then the rotations are undone in reverse.

#ifndef RECOVERED_COM_UPDATE_MATRIX_CPP
#define RECOVERED_COM_UPDATE_MATRIX_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    void update_matrix(unsigned int flag);
};

struct CHARA_JNT_INFO {
    unsigned char _pad_0[13];
    unsigned char mJnt_no0;         // +0xd
    unsigned char mJnt_no1;         // +0xe
};

struct JNT_WORK {
    sceVu0FMATRIX mMat;
    unsigned char _pad_40[160];
};

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mGroup;           // +0x8
    unsigned char mId;              // +0x9
    unsigned char _pad_a[70];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[127];
    JNT_WORK *mpJnt;                // +0xd0
    unsigned char _pad_d4[884];
    unsigned long m448;             // +0x448
    unsigned char _pad_450[166];
    short m4f6;                     // +0x4f6
    short m4f8;                     // +0x4f8
    short m4fa;                     // +0x4fa
    unsigned char _pad_4fc[251];
    unsigned char mUpdate;          // +0x5f7
    void com_update_matrix(void);
};

extern CHARA_JNT_INFO **DAT_00432c40[];

extern "C" int Dir_value_get(int);

#define DIR_RAD(a) (0.0015339808f * (float)Dir_value_get(a))

void classCHARACTER::com_update_matrix(void)
{
    unsigned int jnt_no0;
    unsigned int jnt_no1;

    if (DAT_00432c40[mGroup][mId] != 0) {
        jnt_no0 = DAT_00432c40[mGroup][mId]->mJnt_no0;
        jnt_no1 = DAT_00432c40[mGroup][mId]->mJnt_no1;
        if (m4fa)
            sceVu0RotMatrixX(mpJnt[jnt_no0].mMat, mpJnt[jnt_no0].mMat, DIR_RAD(-m4fa));
        if (m4f8)
            sceVu0RotMatrixY(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(-m4f8));
        if ((m448 & 0xc0) != 0xc0 && m4f6) {
            sceVu0RotMatrixX(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(-m4f6));
            if ((m448 & 0xc0) == 0x40)
                sceVu0RotMatrixZ(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(m4f6) / 2.0f);
        }
        mModel.update_matrix(0);
        if ((m448 & 0xc0) != 0xc0 && m4f6) {
            if ((m448 & 0xc0) == 0x40)
                sceVu0RotMatrixZ(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(-m4f6) / 2.0f);
            sceVu0RotMatrixX(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(m4f6));
        }
        if (m4f8)
            sceVu0RotMatrixY(mpJnt[jnt_no1].mMat, mpJnt[jnt_no1].mMat, DIR_RAD(m4f8));
        if (m4fa)
            sceVu0RotMatrixX(mpJnt[jnt_no0].mMat, mpJnt[jnt_no0].mMat, DIR_RAD(m4fa));
    } else {
        mModel.update_matrix(0);
    }
    mUpdate = 1;
}

#endif

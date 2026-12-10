// Recovered from c_mimeseq.cpp: move_update at 0x31b520, 916 bytes.

// Recovered from c_mimeseq.cpp: classMIMESEQ::move_update at 0x31b520,
// 916 bytes. While a request is pending and the mime is in eye mode, it
// checks that the tracked part is visible (part position transformed by its
// world matrix, view clip test, projected size at least 0.01) and then
// copies the eye matrix into two consecutive eye work entries, before
// calling shape_move_parts for the part.
//
// Matching notes:
//  - the eye rows are copied with Vu0CopyVectorSched (lq and sq as two
//    separate non-volatile asm statements), so MWCC keeps each address in a
//    register and schedules the loads ahead; a plain __int128 assignment
//    folds %lo into the lq offset;
//  - the parts count test must be written `> 2`: `>= 3` gives
//    `slti v1,v1,3` where retail has `slti at,v1,3`;
//  - pParts is computed before pParts_tbl.

#ifndef RECOVERED_MOVE_UPDATE_CPP
#define RECOVERED_MOVE_UPDATE_CPP

#include "include/vu0.h"

struct MOD_PARTS_TBL {
    float mPos[4];                 // +0x00
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char mMat_no;         // +0x19
    unsigned char _pad_1a[0x50 - 0x1a];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[4];
    unsigned int mAttr;            // +0x04
    unsigned char _pad_8[0x180 - 0x8];
};

struct MOD_HEAD {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL mParts_tbl[1];   // +0x10
};

struct MD_EYE_WORK {
    float mMat[3][4];              // +0x00
    unsigned char _pad_30[0xe0 - 0x30];
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;       // +0x00
    unsigned char _pad_4[0x68 - 0x4];
    unsigned short mParts_num;     // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MOD_HEAD * mpMod;              // +0x78
    MD_PARTS_WORK * mpParts;       // +0x7c
    MD_EYE_WORK * mpEye;           // +0x80
    unsigned char _pad_84[0x164 - 0x84];
    float (*mpWmat)[4][4];         // +0x164
};

class classMIMESEQ {
public:
    unsigned char _pad_0[0x10];
    classMODEL_BASE * mpModel;     // +0x10
    unsigned char _pad_14[0x1d - 0x14];
    unsigned char mMode;           // +0x1d
    unsigned char _pad_1e[2];
    unsigned int mParts_no;        // +0x20
    unsigned int mEye_no;          // +0x24
    unsigned int mEye_flag;        // +0x28
    unsigned char _pad_2c[0x74 - 0x2c];
    unsigned int mReq;             // +0x74
    unsigned int mReq_on;          // +0x78
    unsigned char mActive;         // +0x7c
    void move_update(void);
};

extern float DAT_004d3ab0[4][4] __attribute__((section(".data")));
extern float DAT_004d38b0[4][4] __attribute__((section(".data")));
extern float DAT_00556c00[4][4] __attribute__((section(".data")));
extern int DAT_00556bf0[4] __attribute__((section(".data")));
extern unsigned int DAT_004ea198;
extern unsigned int DAT_004ea168;

extern "C" int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
extern "C" void MIMESEQ_get_eye_matrix(classMIMESEQ *, void *);
extern "C" void shape_move_parts(classMODEL_BASE *, unsigned int);

void classMIMESEQ::move_update(void)
{
    MD_PARTS_WORK * pParts;
    MOD_PARTS_TBL * pParts_tbl;

    if (mActive == 0) return;
    if (mReq_on == 0) mReq = 0;
    if (mReq == 0) return;
    mReq = 0;
    if (DAT_004ea198 & 0x20) return;
    if (DAT_004ea168 & 0x4000) return;
    if (mMode == 0) return;
    if (mParts_no == 0xffffffffUL) return;
    if (mEye_flag != 0) {
        classMODEL_BASE * pModel = mpModel;
        pParts = &pModel->mpParts[mParts_no];
        pParts_tbl = &pModel->mpMod->mParts_tbl[mParts_no];
        if (pModel->mAttribute & 1) return;
        if (pParts->mAttr & 0x8000000) return;
        if (pModel->mpWmat == 0) return;
        Vu0ApplyMatrixKeepW((float *)0x70001f70, pModel->mpWmat[pParts_tbl->mMat_no], pParts_tbl->mPos);
        if (Vu0ViewClipFlag(DAT_004d3ab0, (float *)0x70001f70) & 0xf0) return;
        Vu0_rot_trans_pers_NClip_Zofs(DAT_00556bf0, (float *)0x70001f70, DAT_004d38b0, (float *)0x70001cec, 0);
        if (mpModel->mParts_num > 2) {
            if (pParts_tbl->mPos[3] * *(float *)0x70001cec < 0.01f) return;
        } else {
            if (pParts_tbl->mPos[3] * *(float *)0x70001cec < 0.01f) return;
        }
    }
    if (mEye_no != 0xffffffffUL) {
        MIMESEQ_get_eye_matrix(this, DAT_00556c00);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no].mMat[0], DAT_00556c00[0]);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no].mMat[1], DAT_00556c00[1]);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no].mMat[2], DAT_00556c00[2]);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no + 1].mMat[0], DAT_00556c00[0]);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no + 1].mMat[1], DAT_00556c00[1]);
        Vu0CopyVectorSched(mpModel->mpEye[mEye_no + 1].mMat[2], DAT_00556c00[2]);
    }
    shape_move_parts(mpModel, mParts_no);
}

#endif

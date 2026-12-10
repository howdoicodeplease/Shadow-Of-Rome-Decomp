// Recovered from c_character.cpp: snd_seq_call_main at 0x1b4650, 1724 bytes.
// snd_seq_call_main: 16-aligned sndatr struct, int atr in inline, (long) id expr, row pointer local

// Recovered from c_character.cpp: snd_seq_call_main at 0x1b4650, 1724 bytes.
// classCHARACTER::snd_seq_call_main: fire the motion sound sequence bits, then the down / foot-step effects

#ifndef RECOVERED_SND_SEQ_CALL_MAIN_CPP
#define RECOVERED_SND_SEQ_CALL_MAIN_CPP

#include "include/vu0.h"

class classSND_ATR;

class SNDATR_INFO {
public:
    unsigned char mId;
    unsigned char _pad_1[15];
} __attribute__((aligned(16)));

class MOTION_SE_SEQUENCE {
public:
    unsigned char _pad_0[8];
    unsigned int mSeq[1][8];        // +0x8
};

class MOTION_DATA {
public:
    unsigned char _pad_0[0x324];
    MOTION_SE_SEQUENCE *mpSe_seq;   // +0x324
};

class MOTION_WORK {
public:
    unsigned char _pad_0[0x1d0];
    MOTION_DATA *mpData;            // +0x1d0
};

class EM_FOOT_EFC_WORK {
public:
    unsigned char mUse;
    signed char mJoint;             // +0x1
    unsigned char _pad_2[14];
    sceVu0FVECTOR mOffset;          // +0x10
};

class classCHARACTER {
public:
    unsigned char mBe_flag;
    unsigned char mKind;                // +0x1
    unsigned char _pad_2[0x90 - 2];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    sceVu0FMATRIX *mpMat;               // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    MOTION_WORK *mpMotion;              // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long mStatus;              // +0x448
    unsigned char _pad_450[0x6e0 - 0x450];
    EM_FOOT_EFC_WORK mFoot_b[4];        // +0x6e0
    unsigned char _pad_760[0x920 - 0x760];
    EM_FOOT_EFC_WORK mFoot_a[4];        // +0x920
    void snd_seq_call_main(unsigned int seq);
};

extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));

extern "C" {
void se_motionsequence_call(unsigned char, unsigned int, float *, unsigned int, unsigned char,
                            unsigned char);
int get_sndatr_id(classSND_ATR *, void *, float *, float);
int Get_sndatr_id(void *, float *, float);
unsigned int Set_down_efc(float *, unsigned int, unsigned int);
unsigned int Set_foot_efc(float *, unsigned int, unsigned int);
}

inline unsigned char down_sndatr_get(float *pPos)
{
    int atr;

    get_sndatr_id(&DAT_004b1f54, &atr, pPos, 10.0f);
    return atr;
}

#define FOOT_EFC(mat_no, foot_no)                                                      \
    switch (mKind) {                                                                   \
    case 0:                                                                            \
        foot_offset[0] = 0.0f;                                                         \
        foot_offset[1] = -7.0f;                                                        \
        foot_offset[2] = 0.0f;                                                         \
        foot_offset[3] = 1.0f;                                                         \
        sceVu0ApplyMatrix(pos, mpMat[mat_no], foot_offset);                            \
        break;                                                                         \
    case 2:                                                                            \
        pFoot = &mFoot_a[foot_no];                                                     \
        sceVu0ApplyMatrix(pos, mpMat[pFoot->mJoint], pFoot->mOffset);                  \
        break;                                                                         \
    case 3:                                                                            \
        pFoot = &mFoot_b[foot_no];                                                     \
        sceVu0ApplyMatrix(pos, mpMat[pFoot->mJoint], pFoot->mOffset);                  \
        break;                                                                         \
    case 1:                                                                            \
        foot_offset[0] = 0.0f;                                                         \
        foot_offset[1] = -7.0f;                                                        \
        foot_offset[2] = 0.0f;                                                         \
        foot_offset[3] = 1.0f;                                                         \
        sceVu0ApplyMatrix(pos, mpMat[mat_no], foot_offset);                            \
        break;                                                                         \
    }                                                                                  \
    Get_sndatr_id(&sndatr, pos, 5.0f);                                                 \
    Set_foot_efc(pos, sndatr.mId, efc_type);

void classCHARACTER::snd_seq_call_main(unsigned int seq)
{
    MOTION_SE_SEQUENCE *pTbl1;
    int d0;
    int d1;
    unsigned int dat;
    int efc_type;
    EM_FOOT_EFC_WORK *pFoot;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR foot_offset;
    SNDATR_INFO sndatr;
    unsigned int *pDat;

    pTbl1 = mpMotion->mpData->mpSe_seq;
    efc_type = 0;
    if (pTbl1 == 0) {
        return;
    }
    pDat = pTbl1->mSeq[seq & 0xff];
    for (d0 = 0; d0 < 8; d0++) {
        dat = pDat[d0];
        if (dat != 0) {
            for (d1 = 0; d1 < 32; d1++) {
                if (dat & 1) {
                    se_motionsequence_call((long)(d0 * 32 + d1), (unsigned int)this, mPos, 0, 0, 0);
                }
                dat >>= 1;
            }
        }
    }
    if ((seq & 0x200) && (seq & 0x800) && (seq & 0x400)) {
        switch (mStatus & 7) {
        case 0:
            efc_type = 0;
            break;
        case 1:
        case 3:
            efc_type = 1;
            break;
        case 2:
            efc_type = 2;
            break;
        }
        if (seq & 0x100) {
            Set_down_efc(mpMat[0][3], down_sndatr_get(mpMat[0][3]), efc_type);
            return;
        }
        Set_down_efc(mpMat[9][3], down_sndatr_get(mpMat[9][3]), efc_type);
        return;
    }
    switch (mStatus & 7) {
    case 0:
        efc_type = 0;
        break;
    case 1:
    case 3:
        efc_type = 1;
        break;
    case 2:
        efc_type = 2;
        break;
    }
    if (seq & 0x200) {
        FOOT_EFC(3, 0)
    }
    if (seq & 0x100) {
        FOOT_EFC(6, 1)
    }
    if (seq & 0x800) {
        FOOT_EFC(3, 2)
    }
    if (seq & 0x400) {
        FOOT_EFC(6, 3)
    }
}

#endif

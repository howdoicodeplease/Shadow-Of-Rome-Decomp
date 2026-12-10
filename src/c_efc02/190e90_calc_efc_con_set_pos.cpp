// Recovered from c_efc02.cpp: calc_efc_con_set_pos at 0x190e90, 720 bytes.

#ifndef RECOVERED_CALC_EFC_CON_SET_POS_CPP
#define RECOVERED_CALC_EFC_CON_SET_POS_CPP

// Recovered from c_efc02.cpp: calc_efc_con_set_pos at 0x190e90, 720 bytes.
// Works out the world position of an effect attached to something. Bits 0-1
// of Calc_flag say what it is attached to (1: a character's bone, 2: a
// model's world matrix, otherwise another effect), bits 4-5 how the effect's
// offset is used (0: turned by the matrix, 1: added, else ignored) and bit 7
// uses a character's position instead of its bone. When the character or
// effect it hangs on has gone away it drops the link and returns the value of
// bit 6; otherwise it writes the position (w = 1) and returns 1.

#include "include/vu0.h"

struct EFC_CON_CHARA {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    sceVu0FMATRIX *mpJnt_mat;       // +0xe0
};

struct EFC_CON_MODEL {
    sceVu0FMATRIX mWorld;           // +0x0
};

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x2e];
    void *mpCon;                    // +0x40
    unsigned char _pad_44[4];
    short mAng[4];                  // +0x48
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x10];
    sceVu0FVECTOR mOfs;             // +0x70
};

#define SPR_MAT ((float (*)[4])0x70000200)

extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
void Vu0_make_matrix_YXZ(float (*m)[4], short *ang);

unsigned int calc_efc_con_set_pos(classEFFECT *pEfc, unsigned char Mat_no, unsigned char Calc_flag, float *Pos)
{
    classEFFECT *pCon;

    switch (Calc_flag & 3) {
    case 1:
        if (((EFC_CON_CHARA *)pEfc->mpCon)->mFlag & 0x18) {
            pEfc->mpCon = 0;
            return (Calc_flag & 0x40) ? 1 : 0;
        }
        if (Calc_flag & 0x80) {
            if (((Calc_flag >> 4) & 3) == 1) {
                Vu0AddVector(Pos, ((EFC_CON_CHARA *)pEfc->mpCon)->mPos, pEfc->mOfs);
            } else {
                sceVu0CopyVector(Pos, ((EFC_CON_CHARA *)pEfc->mpCon)->mPos);
            }
        } else {
            switch ((Calc_flag >> 4) & 3) {
            case 0:
                sceVu0ApplyMatrix(Pos, ((EFC_CON_CHARA *)pEfc->mpCon)->mpJnt_mat[Mat_no], pEfc->mOfs);
                break;
            case 1:
                Vu0AddVector(Pos, ((EFC_CON_CHARA *)pEfc->mpCon)->mpJnt_mat[Mat_no][3], pEfc->mOfs);
                break;
            default:
                sceVu0CopyVector(Pos, ((EFC_CON_CHARA *)pEfc->mpCon)->mpJnt_mat[Mat_no][3]);
                break;
            }
        }
        break;
    case 2:
        switch ((Calc_flag >> 4) & 3) {
        case 0:
            sceVu0ApplyMatrix(Pos, ((EFC_CON_MODEL *)pEfc->mpCon)->mWorld, pEfc->mOfs);
            break;
        case 1:
            Vu0AddVector(Pos, ((EFC_CON_MODEL *)pEfc->mpCon)->mWorld[3], pEfc->mOfs);
            break;
        default:
            sceVu0CopyVector(Pos, ((EFC_CON_MODEL *)pEfc->mpCon)->mWorld[3]);
            break;
        }
        break;
    default:
        pCon = (classEFFECT *)pEfc->mpCon;
        if (pCon->mStatus & 0x80) {
            pEfc->mpCon = 0;
            return (Calc_flag & 0x40) ? 1 : 0;
        }
        switch ((Calc_flag >> 4) & 3) {
        case 0:
            Vu0_make_matrix_YXZ(SPR_MAT, pCon->mAng);
            sceVu0CopyVector(SPR_MAT[3], pCon->mPos);
            sceVu0ApplyMatrix(Pos, SPR_MAT, pEfc->mOfs);
            break;
        case 1:
            Vu0AddVector(Pos, pCon->mPos, pEfc->mOfs);
            break;
        default:
            sceVu0CopyVector(Pos, pCon->mPos);
            break;
        }
        break;
    }
    Pos[3] = 1.0f;
    return 1;
}

#endif

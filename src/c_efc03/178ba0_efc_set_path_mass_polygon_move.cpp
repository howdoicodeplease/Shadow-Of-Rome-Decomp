// Recovered from c_efc03.cpp: efc_set_path_mass_polygon_move at 0x178ba0, 484 bytes.

#ifndef RECOVERED_EFC_SET_PATH_MASS_POLYGON_MOVE_CPP
#define RECOVERED_EFC_SET_PATH_MASS_POLYGON_MOVE_CPP

// Recovered from c_efc03.cpp: efc_set_path_mass_polygon_move at 0x178ba0, 484 bytes.
// Per-frame move of a polygon packet that follows a path: runs the common
// move, counts down the life, advances the rotation, then steps its path
// timer by its speed (wrapping on looping paths, otherwise stopping at either
// end), and places the packet at the path offset for the generator's angle,
// transformed by the generator matrix when there is one, plus its base
// position.

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PATH_DATA {
    unsigned char mNum;             // +0x0
};

struct EFC_SET_PATH_PARAM {
    unsigned char mType;            // +0x0
    unsigned char mFlag;            // +0x1
    unsigned short mTimer;          // +0x2
    unsigned char _pad_4[8];
    EFC_PATH_DATA *pPath;           // +0xc
};

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[0x1c];
    short mLife;                    // +0x1c
    short mRot;                     // +0x1e
    sceVu0FVECTOR mPos;             // +0x20
    sceVu0FVECTOR mSpd;             // +0x30
    sceVu0FVECTOR mBase;            // +0x40
    unsigned char _pad_50[0xc];
    short mLife_add;                // +0x5c
    short mRot_add;                 // +0x5e
};

struct EFC_PCKT_PATH_MASS_POLYGON {
    EFC_PCKT_GEN_POLYGON mGen;
    signed char mTimer_spd_add;     // +0x60
    unsigned char _pad_61;
    short mTimer_spd;               // +0x62
    short mAng_x;                   // +0x64
    short mAng_y;                   // +0x66
    unsigned char _pad_68[8];
    EFC_SET_PATH_PARAM mParam;      // +0x70
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x48];
    short mAng_x;                   // +0x48
    short mAng_y;                   // +0x4a
};

struct SPR_WORK {
    sceVu0FVECTOR mVec;             // 0x70000000
    unsigned char _pad_10[0x230];
    sceVu0FMATRIX mMat;             // 0x70000240
    short mAng[4];                  // 0x70000280
    unsigned char _pad_288[0x58];
    classEFC_SET_GENERATOR_MAIN *pEfc; // 0x700002e0
    int mMat_flag;                  // 0x700002e4
};
#define SPR ((SPR_WORK *)0x70000000)

unsigned int efc_set_pckt_gen_polygon_move_common(EFC_PCKT_GEN_POLYGON *);
void calc_efc_set_path_ofs(EFC_SET_PATH_PARAM *pParam, short *ang, float *ofs);

unsigned int efc_set_path_mass_polygon_move(EFC_PCKT_HEAD *pHead)
{
    classEFC_SET_GENERATOR_MAIN *pEfc = SPR->pEfc;
    EFC_PCKT_PATH_MASS_POLYGON *pPckt = (EFC_PCKT_PATH_MASS_POLYGON *)pHead;
    EFC_SET_PATH_PARAM *pParam;
    int temp;
    int timer;

    if (!efc_set_pckt_gen_polygon_move_common(&pPckt->mGen)) {
        return 0;
    }
    temp = pPckt->mGen.mLife + pPckt->mGen.mLife_add;
    if (temp <= 0) {
        return 0;
    }
    pPckt->mGen.mLife = temp;
    pPckt->mGen.mRot = (unsigned short)(pPckt->mGen.mRot + pPckt->mGen.mRot_add) & 0xfff;
    pParam = &pPckt->mParam;
    if (!(pParam->mFlag & 0x80)) {
        timer = pParam->mTimer;
        if (pParam->mFlag & 2) {
            temp = pParam->pPath->mNum * 1000 - 1;
        } else {
            temp = (pParam->pPath->mNum - 1) * 1000 - 1;
        }
        timer += pPckt->mTimer_spd;
        pPckt->mTimer_spd += pPckt->mTimer_spd_add;
        if (timer < 0) {
            if (pParam->mFlag & 2) {
                timer += temp;
            } else {
                pParam->mFlag |= 0x80;
                timer = 0;
            }
        } else if (temp < timer) {
            if (pParam->mFlag & 2) {
                timer -= temp;
            } else {
                timer = temp;
                pParam->mFlag |= 0x80;
            }
        }
        pParam->mTimer = timer;
    }
    SPR->mAng[0] = pEfc->mAng_x + pPckt->mAng_x;
    SPR->mAng[1] = pEfc->mAng_y + pPckt->mAng_y;
    SPR->mAng[2] = 0;
    calc_efc_set_path_ofs(pParam, SPR->mAng, SPR->mVec);
    if (SPR->mMat_flag) {
        sceVu0ApplyMatrix(SPR->mVec, SPR->mMat, SPR->mVec);
    }
    Vu0AddVector(pPckt->mGen.mPos, SPR->mVec, pPckt->mGen.mBase);
    return 1;
}

#endif

// Recovered from c_efc03.cpp: efc_set_pckt_gen_polygon_move at 0x1792c0, 224 bytes.

// Recovered from c_efc03.cpp: efc_set_pckt_gen_polygon_move at 0x1792c0, 224 bytes.
// Per-frame move of a polygon packet generator: runs the common move, counts
// down the life (stopping at zero), advances the rotation, and unless frozen
// for one frame (flag 8) integrates velocity into position and acceleration
// into velocity.

#ifndef RECOVERED_EFC_SET_PCKT_GEN_POLYGON_MOVE_CPP
#define RECOVERED_EFC_SET_PCKT_GEN_POLYGON_MOVE_CPP

#include "include/vu0.h"

struct EFC_PCKT_HEAD;

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[0x1c];
    short mLife;                // +0x1c
    short mRot;                 // +0x1e
    sceVu0FVECTOR mPos;         // +0x20
    sceVu0FVECTOR mSpd;         // +0x30
    sceVu0FVECTOR mAcc;         // +0x40
    unsigned char _pad_50;
    unsigned char mFlag;        // +0x51
    unsigned char _pad_52[0x5c - 0x52];
    short mLife_add;            // +0x5c
    short mRot_add;             // +0x5e
};

unsigned int efc_set_pckt_gen_polygon_move_common(EFC_PCKT_GEN_POLYGON *);

unsigned int efc_set_pckt_gen_polygon_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_GEN_POLYGON *pPckt = (EFC_PCKT_GEN_POLYGON *)pHead;
    int temp;

    if (!efc_set_pckt_gen_polygon_move_common(pPckt)) {
        return 0;
    }
    temp = pPckt->mLife + pPckt->mLife_add;
    if (temp <= 0) {
        return 0;
    }
    pPckt->mLife = temp;
    pPckt->mRot = (unsigned short)(pPckt->mRot + pPckt->mRot_add) & 0xfff;
    if (pPckt->mFlag & 0xc) {
        if (pPckt->mFlag & 8) {
            pPckt->mFlag &= ~8;
        } else {
            Vu0AddVector(pPckt->mPos, pPckt->mPos, pPckt->mSpd);
            Vu0AddVector(pPckt->mSpd, pPckt->mSpd, pPckt->mAcc);
        }
        pPckt->mPos[3] = 1.0f;
    }
    return 1;
}

#endif

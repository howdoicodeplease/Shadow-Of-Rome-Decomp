// Recovered from c_snddrv.cpp: se_req at 0x229250, 432 bytes.
// big10 clean C

// Recovered from c_snddrv.cpp: classSNDDRV::se_req at 0x229250. Queues
// one sound effect request: fills the next free SE entry (up to 64) with
// the id, distance id, flags, parameters and position.

#ifndef RECOVERED_SE_REQ_CPP
#define RECOVERED_SE_REQ_CPP

#include "include/vu0.h"

struct SE_ENTRY {
    float mPos[4];                  // +0x00
    union {
        unsigned int mG_I_T_R;      // +0x10
        struct {
            unsigned char _b[3];
            unsigned char mGroup;   // +0x13
        } g;
    } u;
    unsigned int mDis_id;           // +0x14
    unsigned int mFlg;              // +0x18
    unsigned char mReq;             // +0x1c
    unsigned char _pad_1d;
    signed char mPar0;              // +0x1e
    signed char mPar1;              // +0x1f
    unsigned int mPar2;             // +0x20
    unsigned char _pad_24[4];
    unsigned int mVoice;            // +0x28
    int m2c;                        // +0x2c
    int mP0;                        // +0x30
    int mP1;                        // +0x34
    int m38;                        // +0x38
    int m3c;                        // +0x3c
    unsigned char _pad_40[8];
    float mVol;                     // +0x48
    unsigned char mId;              // +0x4c
    unsigned char _pad_4d[3];
};

class classSNDDRV {
public:
    unsigned char _pad_0[0xd90];
    SE_ENTRY mSe_entry[64];         // +0xd90
    unsigned char _pad_2190[0x3171 - 0x2190];
    unsigned char mSe_entry_num;    // +0x3171
    void se_req(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, signed char Par1, unsigned int Par2);
};

extern unsigned char DAT_00507ec4;
extern unsigned int DAT_004ea16c;

void classSNDDRV::se_req(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, signed char Par1, unsigned int Par2)
{
    SE_ENTRY *pSe_entry;

    if (G_I_T_R == 0xffffffff) {
        return;
    }
    if (DAT_00507ec4 == 0) {
        return;
    }
    if (DAT_004ea16c & 0x100) {
        return;
    }
    if (mSe_entry_num >= 64) {
        return;
    }
    pSe_entry = &mSe_entry[mSe_entry_num];
    pSe_entry->u.mG_I_T_R = (G_I_T_R & 0xffffff00) | 0xf;
    pSe_entry->mId = G_I_T_R;
    pSe_entry->mReq = 1;
    pSe_entry->mDis_id = dis_id;
    pSe_entry->mFlg = flg;
    pSe_entry->mPar0 = Par0;
    pSe_entry->mPar1 = Par1;
    pSe_entry->mPar2 = Par2;
    pSe_entry->mVoice = 0;
    pSe_entry->m2c = 0;
    pSe_entry->mP0 = 0;
    pSe_entry->mP1 = 0;
    pSe_entry->m38 = 0;
    pSe_entry->m3c = 0;
    if (pSe_entry->mFlg & 4) {
        pSe_entry->mVoice = pSe_entry->u.g.mGroup;
    } else {
        pSe_entry->mVoice = pSe_entry->u.g.mGroup | 0x80000000;
    }
    if (pSe_entry->mFlg & 0x100) {
        pSe_entry->mVoice |= 0x4000000;
    }
    if ((pSe_entry->mFlg & 0x40) || (pSe_entry->mFlg & 0x80) || (pSe_entry->mFlg & 0x20)) {
        pSe_entry->mP0 = Par0;
    }
    if (pSe_entry->mFlg & 0x20) {
        pSe_entry->mP0 = Par0;
        pSe_entry->mP1 = Par1;
    }
    if (Fv == 0) {
        pSe_entry->mFlg |= 1;
        pSe_entry->mPos[0] = 0;
        pSe_entry->mPos[1] = 0;
        pSe_entry->mPos[2] = 0;
        pSe_entry->mPos[3] = 0;
        pSe_entry->mVol = 1.0f;
    } else {
        pSe_entry->mPos[0] = Fv[0];
        pSe_entry->mPos[1] = Fv[1];
        pSe_entry->mPos[2] = Fv[2];
        pSe_entry->mPos[3] = 1.0f;
        pSe_entry->mVol = Fv[3];
    }
    mSe_entry_num++;
}

#endif
